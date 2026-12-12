// SPDX-License-Identifier: GPL-2.0-or-later
#include "RGBController_BiostarVividLED.h"
#include "LogManager.h"
#include <algorithm>
RGBController_BiostarVividLED::RGBController_BiostarVividLED(i2c_smbus_interface* bus, const BiostarVividLEDController::State& s) : controller(bus)
{
    name = "BIOSTAR A620MP-E PRO";
    vendor = "BIOSTAR";
    description = "VIVID LED V14 - 5V ARGB";
    version = "V14";
    location = std::string(bus->info.device_name) + ": 0x58";
    type = DEVICE_TYPE_MOTHERBOARD;
    const char* names[] = {"Off", "Meteor", "Lightning", "Wave", "Starry Sky", "Rainbow", "Aurora", "Breathe", "Shine", "Static"};
    const RGBColor initial = ToRGBColor(s.red, s.green, s.blue);
    for(int i = 0; i < 10; ++i)
    {
        mode m;
        m.name = names[i];
        m.value = i ? 0x80 + i : 0;
        if(i)
        {
            m.flags = MODE_FLAG_HAS_BRIGHTNESS;
            m.brightness_min = 0; m.brightness_max = 255; m.brightness = s.brightness;
            if(i != 9)
            {
                m.flags |= MODE_FLAG_HAS_SPEED;
                m.speed_min = 1; m.speed_max = 255; m.speed = 256 - std::max(1, int(s.speed));
            }
            if(i == 9)
            {
                m.flags |= MODE_FLAG_HAS_PER_LED_COLOR;
                m.color_mode = MODE_COLORS_PER_LED;
            }
        }
        modes.push_back(m);
    }
    zone z;
    z.name = "5V ARGB"; z.type = ZONE_TYPE_SINGLE;
    z.leds_min = z.leds_max = z.leds_count = 1;
    zones.push_back(z);
    led l; l.name = "5V ARGB"; l.value = 0; leds.push_back(l);
    SetupColors();
    colors[0] = initial;
    if(s.effect < 0x81 || s.effect > 0x89)
    {
        LOG_WARNING("[BIOSTAR V14] Unknown initial mode 0x%02X; select an effect to initialize", unsigned(s.effect));
        active_mode = 0;
    }
    else
    {
        active_mode = (s.enable & 0x80) ? s.effect - 0x80 : 0;
    }
}
RGBController_BiostarVividLED::~RGBController_BiostarVividLED() { Shutdown(); }
void RGBController_BiostarVividLED::DeviceUpdateLEDs()
{
    if(active_mode != 9 || colors.empty()) return;
    const RGBColor c = colors[0];
    if(!controller.SetColor(RGBGetRValue(c), RGBGetGValue(c), RGBGetBValue(c)))
        LOG_WARNING("[BIOSTAR V14] RGB write failed");
}
void RGBController_BiostarVividLED::DeviceUpdateZoneLEDs(int zone) { if(zone == 0) DeviceUpdateLEDs(); }
void RGBController_BiostarVividLED::DeviceUpdateSingleLED(int led) { if(led == 0) DeviceUpdateLEDs(); }
void RGBController_BiostarVividLED::DeviceUpdateMode()
{
    if(active_mode < 0 || active_mode >= int(modes.size()) || colors.empty()) return;
    const mode& m = modes[active_mode];
    const RGBColor c = colors[0];
    BiostarVividLEDController::State s = {};
    s.effect = uint8_t(m.value);
    s.red = RGBGetRValue(c); s.green = RGBGetGValue(c); s.blue = RGBGetBValue(c);
    s.brightness = uint8_t(std::min(m.brightness, 255u));
    s.speed = uint8_t(256u - std::max(1u, std::min(m.speed, 255u)));
    if(!controller.Apply(s, active_mode != 0, active_mode == 9, (m.flags & MODE_FLAG_HAS_SPEED) != 0))
        LOG_WARNING("[BIOSTAR V14] Mode update failed (possibly partial)");
}
