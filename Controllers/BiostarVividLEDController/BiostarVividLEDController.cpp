// SPDX-License-Identifier: GPL-2.0-or-later
#include "BiostarVividLEDController.h"
std::recursive_mutex BiostarVividLEDController::channel_mutex;
int BiostarVividLEDController::ReadByte(uint8_t reg)
{
    const int value = bus->i2c_smbus_read_byte_data(address, reg);
    if(value < 0 || value > 255) { last_error = reg; return -1; }
    return value;
}
bool BiostarVividLEDController::WriteByte(uint8_t reg, uint8_t value)
{
    if(bus->i2c_smbus_write_byte_data(address, reg, value) != 0) { last_error = reg; return false; }
    return true;
}
bool BiostarVividLEDController::ReadState(State& s)
{
    std::lock_guard<std::recursive_mutex> lock(channel_mutex);
    last_error = -1;
    if(ReadByte(0x03) != 0x14) { last_error = 0x03; return false; }
    const int en = ReadByte(0x97), effect = ReadByte(base), red = ReadByte(base + 1);
    const int gb = bus->i2c_smbus_read_word_data(address, base + 2);
    const int brightness = ReadByte(base + 4), speed = ReadByte(base + 5);
    if(gb < 0 || gb > 65535) last_error = base + 2;
    if(en < 0 || effect < 0 || red < 0 || gb < 0 || gb > 65535 || brightness < 0 || speed < 0) return false;
    s = {uint8_t(en), uint8_t(effect), uint8_t(red), uint8_t(gb & 255), uint8_t(gb >> 8), uint8_t(brightness), uint8_t(speed)};
    return true;
}
bool BiostarVividLEDController::SetColor(uint8_t red, uint8_t green, uint8_t blue, bool cached)
{
    std::lock_guard<std::recursive_mutex> lock(channel_mutex);
    const bool write_r = !cached || !cache_valid || red != last_red;
    const bool write_gb = !cached || !cache_valid || green != last_green || blue != last_blue;
    if(write_r && !WriteByte(base + 1, red)) { cache_valid = false; settings_valid = false; return false; }
    if(write_gb && bus->i2c_smbus_write_word_data(address, base + 2, uint16_t(green | (uint16_t(blue) << 8))) != 0)
    {
        last_error = base + 2; cache_valid = false; settings_valid = false;
        return false;
    }
    last_red = red; last_green = green; last_blue = blue;
    cache_valid = true;
    return true;
}
bool BiostarVividLEDController::SetEnabled(bool enabled)
{
    std::lock_guard<std::recursive_mutex> lock(channel_mutex);
    const int old = ReadByte(0x97);
    if(old < 0) return false;
    const uint8_t next = uint8_t(enabled ? old | mask : old & ~mask);
    return next == old || WriteByte(0x97, next);
}
bool BiostarVividLEDController::Apply(const State& s, bool enabled, bool color, bool speed)
{
    std::lock_guard<std::recursive_mutex> lock(channel_mutex);
    last_error = -1;
    if(!enabled)
    {
        settings_valid = cache_valid = last_speed_valid = false;
        return SetEnabled(false);
    }
    if(s.effect < 0x81 || s.effect > 0x89 || (speed && s.speed == 0)) return false;
    const bool full = !settings_valid || last_effect != s.effect;
    if(full) cache_valid = false;
    if((full && !WriteByte(base, s.effect)) ||
       (color && !SetColor(s.red, s.green, s.blue, !full)) ||
       ((full || last_brightness != s.brightness) && !WriteByte(base + 4, s.brightness)) ||
       (speed && (full || !last_speed_valid || last_speed != s.speed) && !WriteByte(base + 5, s.speed)) ||
       (full && !SetEnabled(true)))
    {
        settings_valid = cache_valid = last_speed_valid = false;
        return false;
    }
    settings_valid = true;
    last_effect = s.effect; last_brightness = s.brightness;
    if(speed) last_speed = s.speed;
    last_speed_valid = speed;
    return true;
}
