// SPDX-License-Identifier: GPL-2.0-or-later
#include "DetectionManager.h"
#include "RGBController_BiostarVividLED.h"
#include "LogManager.h"
#include <QSettings>
#include <QCoreApplication>
#include <QFile>
#include <QFileInfo>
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
        const QString dir = QCoreApplication::applicationDirPath();
        unsigned fps = 30;
        QFile fps_file(dir + "/SMOOTH-FPS.txt");
        if(fps_file.open(QIODevice::ReadOnly))
        {
            bool ok = false;
            const unsigned v = fps_file.read(32).trimmed().toUInt(&ok);
            if(ok && (v == 10 || v == 20 || v == 30)) fps = v;
        }
        result.push_back(new RGBController_BiostarVividLED(bus, state, false, fps));
        if(QFileInfo::exists(dir + "/ENABLE-ARGB-B.txt"))
        {
            BiostarVividLEDController probe_b(bus, true);
            BiostarVividLEDController::State b = {};
            if(probe_b.ReadState(b))
                result.push_back(new RGBController_BiostarVividLED(bus, b, true, fps));
            else LOG_WARNING("[BIOSTAR V14] Experimental channel B read failed; not registered");
        }
        LOG_WARNING("[BIOSTAR V14] Smooth RGB limit %u FPS; channel B requires explicit opt-in", fps);
        break;
    }
    return result;
}
REGISTER_I2C_DETECTOR("BIOSTAR A620MP-E PRO V14 (experimental)", DetectBiostarVividLED);
