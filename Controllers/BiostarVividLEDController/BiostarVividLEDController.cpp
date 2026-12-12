// SPDX-License-Identifier: GPL-2.0-or-later
#include "BiostarVividLEDController.h"
int BiostarVividLEDController::ReadByte(uint8_t reg)
{
    const int value = bus->i2c_smbus_read_byte_data(address, reg);
    return value >= 0 && value <= 255 ? value : -1;
}
bool BiostarVividLEDController::WriteByte(uint8_t reg, uint8_t value)
{
    return bus->i2c_smbus_write_byte_data(address, reg, value) == 0;
}
bool BiostarVividLEDController::ReadState(State& s)
{
    if(ReadByte(0x03) != 0x14) return false;
    const int en = ReadByte(0x97), effect = ReadByte(0xA4), red = ReadByte(0xA5);
    const int gb = bus->i2c_smbus_read_word_data(address, 0xA6);
    const int brightness = ReadByte(0xA8), speed = ReadByte(0xA9);
    if(en < 0 || effect < 0 || red < 0 || gb < 0 || gb > 65535 || brightness < 0 || speed < 0) return false;
    s = {uint8_t(en), uint8_t(effect), uint8_t(red), uint8_t(gb & 255), uint8_t(gb >> 8), uint8_t(brightness), uint8_t(speed)};
    return true;
}
bool BiostarVividLEDController::SetColor(uint8_t red, uint8_t green, uint8_t blue)
{
    return WriteByte(0xA5, red) && bus->i2c_smbus_write_word_data(address, 0xA6, uint16_t(green | (uint16_t(blue) << 8))) == 0;
}
bool BiostarVividLEDController::SetEnabled(bool enabled)
{
    const int old = ReadByte(0x97);
    if(old < 0) return false;
    const uint8_t next = uint8_t(enabled ? old | 0x80 : old & 0x7F);
    return next == old || WriteByte(0x97, next);
}
bool BiostarVividLEDController::Apply(const State& s, bool enabled, bool color, bool speed)
{
    if(!enabled) return SetEnabled(false);
    if(s.effect < 0x81 || s.effect > 0x89 || (speed && s.speed == 0)) return false;
    return WriteByte(0xA4, s.effect)
        && (!color || SetColor(s.red, s.green, s.blue))
        && WriteByte(0xA8, s.brightness)
        && (!speed || WriteByte(0xA9, s.speed))
        && SetEnabled(true);
}
