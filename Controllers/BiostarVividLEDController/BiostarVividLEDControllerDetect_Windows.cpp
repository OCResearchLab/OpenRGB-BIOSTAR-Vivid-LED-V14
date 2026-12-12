// SPDX-License-Identifier: GPL-2.0-or-later
#include "DetectionManager.h"
#include "RGBController_BiostarVividLED.h"
#include "LogManager.h"
#include <QSettings>
#include <cstring>
static DetectedControllers DetectBiostarVividLED(std::vector<i2c_smbus_interface*>& buses)
{
    DetectedControllers result;
    QSettings bios("HKEY_LOCAL_MACHINE\\HARDWARE\\DESCRIPTION\\System\\BIOS", QSettings::NativeFormat);
    if(bios.value("BaseBoardManufacturer").toString().trimmed().compare("BIOSTAR Group", Qt::CaseInsensitive) != 0 ||
       bios.value("BaseBoardProduct").toString().trimmed().compare("A620MP-E PRO", Qt::CaseInsensitive) != 0) return result;
    for(auto* bus : buses)
    {
        if(!bus || std::strcmp(bus->info.device_name, "PawnIO SMBus PIIX4 0") != 0 ||
           bus->info.pci_vendor != 0x1022 || bus->info.pci_device != 0x790B ||
           bus->info.pci_subsystem_vendor != 0x1565 || bus->info.pci_subsystem_device != 0x370D) continue;
        BiostarVividLEDController probe(bus);
        BiostarVividLEDController::State state = {};
        if(!probe.ReadState(state))
        {
            LOG_WARNING("[BIOSTAR V14] State read failed or unsupported MCU state");
            continue;
        }
        result.push_back(new RGBController_BiostarVividLED(bus, state));
        break;
    }
    return result;
}
REGISTER_I2C_DETECTOR("BIOSTAR A620MP-E PRO V14 (experimental)", DetectBiostarVividLED);
