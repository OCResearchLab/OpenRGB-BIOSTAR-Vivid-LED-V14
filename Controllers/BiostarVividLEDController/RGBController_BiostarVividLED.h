// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once
#include "RGBController.h"
#include "BiostarVividLEDController.h"
class RGBController_BiostarVividLED : public RGBController
{
public:
    RGBController_BiostarVividLED(i2c_smbus_interface* bus, const BiostarVividLEDController::State& state);
    ~RGBController_BiostarVividLED() override;
private:
    BiostarVividLEDController controller;
    void DeviceUpdateLEDs() override;
    void DeviceUpdateZoneLEDs(int zone) override;
    void DeviceUpdateSingleLED(int led) override;
    void DeviceUpdateMode() override;
};
