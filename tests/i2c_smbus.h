#pragma once
#include <cstdint>
class i2c_smbus_interface
{
public:
    virtual int i2c_smbus_read_byte_data(uint8_t,uint8_t)=0;
    virtual int i2c_smbus_read_word_data(uint8_t,uint8_t)=0;
    virtual int i2c_smbus_write_byte_data(uint8_t,uint8_t,uint8_t)=0;
    virtual int i2c_smbus_write_word_data(uint8_t,uint8_t,uint16_t)=0;
};
