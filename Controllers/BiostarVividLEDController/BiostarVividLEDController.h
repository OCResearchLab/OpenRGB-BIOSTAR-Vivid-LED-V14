// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once
#include "i2c_smbus.h"
#include <cstdint>
#include <mutex>
class BiostarVividLEDController
{
public:
    explicit BiostarVividLEDController(i2c_smbus_interface* bus, bool channel_b = false)
        : bus(bus), base(channel_b ? 0xAA : 0xA4), mask(channel_b ? 0x40 : 0x80) {}
    struct State { uint8_t enable, effect, red, green, blue, brightness, speed; };
    bool ReadState(State& state);
    bool Apply(const State& state, bool enabled, bool color, bool speed);
    bool SetColor(uint8_t red, uint8_t green, uint8_t blue, bool cached = false);
    bool SetEnabled(bool enabled);
    int LastErrorRegister() const { return last_error; }
    bool IsEnabled(uint8_t enable) const { return (enable & mask) != 0; }
private:
    static constexpr uint8_t address = 0x58;
    static std::recursive_mutex channel_mutex;
    i2c_smbus_interface* bus;
    const uint8_t base, mask;
    bool cache_valid = false, settings_valid = false;
    bool last_speed_valid = false;
    uint8_t last_effect = 0, last_brightness = 0, last_speed = 0;
    int last_error = -1;
    uint8_t last_red = 0, last_green = 0, last_blue = 0;
    int ReadByte(uint8_t reg);
    bool WriteByte(uint8_t reg, uint8_t value);
};
