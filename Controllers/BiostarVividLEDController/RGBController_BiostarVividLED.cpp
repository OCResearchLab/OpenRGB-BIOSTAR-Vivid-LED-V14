// SPDX-License-Identifier: GPL-2.0-or-later
#include "RGBController_BiostarVividLED.h"
#include "LogManager.h"
#include <algorithm>
using namespace BiostarSmoothRGB;
static Color Extract(RGBColor c)
{
    return {uint8_t(RGBGetRValue(c)), uint8_t(RGBGetGValue(c)), uint8_t(RGBGetBValue(c))};
}
RGBController_BiostarVividLED::RGBController_BiostarVividLED(i2c_smbus_interface* bus,
    const BiostarVividLEDController::State& s, bool channel_b, unsigned requested_fps, const std::string& board_name)
    : controller(bus, channel_b), fps((std::max)(10u, (std::min)(30u, requested_fps)))
{
    name = board_name + (channel_b ? " (ARGB B - experimental)" : "");
    vendor = "BIOSTAR";
    description = channel_b ? "VIVID LED V14 - 5V ARGB B (experimental)" : "VIVID LED V14 - 5V ARGB";
    version = "V14";
    location = std::string(bus->info.device_name) + (channel_b ? ": 0x58 / B" : ": 0x58");
    type = DEVICE_TYPE_MOTHERBOARD;
    const char* names[] = {"Off", "Meteor", "Lightning", "Wave", "Starry Sky", "Rainbow", "Aurora", "Breathe", "Shine", "Static",
                           "Smooth Breathing", "Smooth Color Cycle", "Smooth Color Transition", "Direct"};
    const RGBColor initial = ToRGBColor(s.red, s.green, s.blue);
    for(int i = 0; i < 14; ++i)
    {
        mode m;
        m.name = names[i];
        m.value = i == direct_index ? 0x200 : i >= 10 ? 0x101 + i : (i ? 0x80 + i : 0);
        if(i)
        {
            m.flags = MODE_FLAG_HAS_BRIGHTNESS;
            m.brightness_min = 0; m.brightness_max = 255; m.brightness = s.brightness;
            if(i != 9 && i != direct_index)
            {
                m.flags |= MODE_FLAG_HAS_SPEED;
                m.speed_min = 1; m.speed_max = 255;
                m.speed = i >= 10 ? 237u : 256u - (std::max)(1u, unsigned(s.speed));
            }
            if(i == 9 || i == direct_index)
            {
                m.flags |= MODE_FLAG_HAS_PER_LED_COLOR;
                m.color_mode = MODE_COLORS_PER_LED;
            }
            else if(i != 5)
            {
                m.flags |= MODE_FLAG_HAS_MODE_SPECIFIC_COLOR;
                m.color_mode = MODE_COLORS_MODE_SPECIFIC;
                m.colors_min = m.colors_max = i == 11 ? 3 : (i == 12 ? 2 : 1);
                m.colors.push_back(initial);
                if(m.colors_max >= 2) m.colors.push_back(ToRGBColor(0,0,255));
                if(m.colors_max >= 3) m.colors.push_back(ToRGBColor(0,255,0));
            }
        }
        modes.push_back(m);
    }
    zone z;
    z.name = channel_b ? "5V ARGB B" : "5V ARGB"; z.type = ZONE_TYPE_SINGLE;
    z.leds_min = z.leds_max = z.leds_count = 1;
    zones.push_back(z);
    led l; l.name = z.name; l.value = 0; leds.push_back(l);
    SetupColors();
    colors[0] = initial;
    active_mode = (controller.IsEnabled(s.enable) && s.effect >= 0x81 && s.effect <= 0x89) ? s.effect - 0x80 : 0;
    animation_thread = std::thread(&RGBController_BiostarVividLED::AnimationLoop, this);
}
RGBController_BiostarVividLED::~RGBController_BiostarVividLED()
{
    Shutdown();
    {
        std::lock_guard<std::mutex> lock(animation_mutex);
        stopping = true; running = false;
    }
    animation_cv.notify_all();
    if(animation_thread.joinable()) animation_thread.join();
}
void RGBController_BiostarVividLED::DeviceUpdateLEDs()
{
    std::lock_guard<std::mutex> lock(animation_mutex);
    if(colors.empty()) return;
    if(active_mode == direct_index)
    {
        if(direct_ready) { direct_color = Extract(colors[0]); direct_pending = true; animation_cv.notify_all(); }
        return;
    }
    if(active_mode != 9) return;
    const Color c = Extract(colors[0]);
    if(!controller.SetColor(c.r, c.g, c.b))
        LOG_WARNING("[BIOSTAR V14] RGB write failed, register 0x%02X", unsigned(controller.LastErrorRegister()));
}
void RGBController_BiostarVividLED::DeviceUpdateZoneLEDs(int zone) { if(zone == 0) DeviceUpdateLEDs(); }
void RGBController_BiostarVividLED::DeviceUpdateSingleLED(int led) { if(led == 0) DeviceUpdateLEDs(); }
void RGBController_BiostarVividLED::DeviceUpdateMode()
{
    std::lock_guard<std::mutex> lock(animation_mutex);
    running = false; direct_ready = false; direct_pending = false; direct_errors = 0; ++generation; animation_cv.notify_all();
    if(active_mode < 0 || active_mode >= int(modes.size()) || colors.empty()) return;
    const mode& m = modes[active_mode];
    const bool direct = active_mode == direct_index;
    const bool smooth = active_mode >= 10 && !direct;
    const bool colored = active_mode != 0 && active_mode != 5;
    Color c = Extract(m.colors.empty() ? colors[0] : m.colors[0]);
    palette[0] = c;
    palette[1] = m.colors.size() > 1 ? Extract(m.colors[1]) : Color{0,0,255};
    palette[2] = m.colors.size() > 2 ? Extract(m.colors[2]) : Color{0,255,0};
    period = Period(m.speed);
    if(smooth) c = Sample(m.value - 0x100, 0.0, period, palette);
    BiostarVividLEDController::State s = {};
    s.effect = (smooth || direct) ? 0x89 : uint8_t(m.value);
    s.red = c.r; s.green = c.g; s.blue = c.b;
    s.brightness = uint8_t((std::min)(m.brightness, 255u));
    s.speed = uint8_t(256u - (std::max)(1u, (std::min)(m.speed, 255u)));
    if(!controller.Apply(s, active_mode != 0, colored || smooth, !smooth && (m.flags & MODE_FLAG_HAS_SPEED) != 0))
    {
        LOG_WARNING("[BIOSTAR V14] Mode update failed (possibly partial), register 0x%02X", unsigned(controller.LastErrorRegister()));
        return;
    }
    if(direct)
    {
        direct_ready = true;
        direct_color = c;
        animation_cv.notify_all();
    }
    if(smooth)
    {
        animation_effect = m.value - 0x100;
        epoch = std::chrono::steady_clock::now();
        running = true;
        animation_cv.notify_all();
    }
}
void RGBController_BiostarVividLED::AnimationLoop()
{
    using Clock = std::chrono::steady_clock;
    const auto interval = std::chrono::nanoseconds(1000000000LL / fps);
    std::unique_lock<std::mutex> lock(animation_mutex);
    auto direct_next = Clock::now();
    const auto direct_interval = std::chrono::nanoseconds(33333334);
    while(!stopping)
    {
        animation_cv.wait(lock, [this]{return stopping || running || (direct_ready && direct_pending);});
        if(stopping) break;
        if(direct_ready && direct_pending)
        {
            const unsigned current = generation;
            if(Clock::now() < direct_next &&
               animation_cv.wait_until(lock, direct_next, [this,current]{return stopping || generation != current || !direct_ready;})) continue;
            if(stopping || !direct_ready || generation != current) continue;
            const Color c = direct_color;
            direct_pending = false;
            if(!controller.SetColor(c.r, c.g, c.b, true))
            {
                if(++direct_errors >= 3)
                {
                    direct_ready = false;
                    LOG_WARNING("[BIOSTAR V14] Direct stopped after three consecutive transfer errors, register 0x%02X; reselect Direct to retry", unsigned(controller.LastErrorRegister()));
                }
                else direct_pending = true;
            }
            else direct_errors = 0;
            direct_next = Clock::now() + direct_interval;
            continue;
        }
        const unsigned current = generation;
        unsigned errors = 0;
        auto next = Clock::now() + interval;
        while(running && !stopping && generation == current)
        {
            if(animation_cv.wait_until(lock, next, [this,current]{return stopping || !running || generation != current;})) break;
            const auto now = Clock::now();
            const Color c = Sample(animation_effect, std::chrono::duration<double>(now-epoch).count(), period, palette);
            if(!controller.SetColor(c.r, c.g, c.b, true))
            {
                if(++errors >= 3)
                {
                    running = false;
                    LOG_WARNING("[BIOSTAR V14] Smooth RGB stopped after three consecutive transfer errors, last register 0x%02X; reselect mode to retry", unsigned(controller.LastErrorRegister()));
                }
            }
            else errors = 0;
            next = now + interval;
            if(next <= Clock::now()) next = Clock::now() + interval;
        }
    }
}
