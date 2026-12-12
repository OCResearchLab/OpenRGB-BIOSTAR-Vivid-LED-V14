// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once
#include "i2c_smbus.h"
#include <cstdint>
class BiostarVividLEDController
{
public:
    explicit BiostarVividLEDController(i2c_smbus_interface* bus) : bus(bus) {}
    struct State { uint8_t enable, effect, red, green, blue, brightness, speed; };
    bool ReadState(State& state);
    bool Apply(const State& state, bool enabled, bool color, bool speed);
    bool SetColor(uint8_t red, uint8_t green, uint8_t blue);
    bool SetEnabled(bool enabled);
private:
    static constexpr uint8_t address = 0x58;
    i2c_smbus_interface* bus;
    int ReadByte(uint8_t reg);
    bool WriteByte(uint8_t reg, uint8_t value);
};
