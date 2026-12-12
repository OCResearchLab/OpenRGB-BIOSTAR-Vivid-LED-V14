// SPDX-License-Identifier: GPL-2.0-or-later
#include "DetectionManager.h"
#include "RGBController_BiostarVividLED.h"
#include "LogManager.h"
#include <QSettings>
#include <QCoreApplication>
#include <QFile>
#include <QThread>
#include <cstring>
#include "BiostarBoardPolicy.h"
static DetectedControllers DetectBiostarVividLED(std::vector<i2c_smbus_interface*>& buses)
{
    DetectedControllers result;
    QSettings bios("HKEY_LOCAL_MACHINE\\HARDWARE\\DESCRIPTION\\System\\BIOS", QSettings::NativeFormat);
    const QString manufacturer = bios.value("BaseBoardManufacturer").toString().trimmed();
    const QString product = bios.value("BaseBoardProduct").toString().trimmed();
    if(manufacturer.compare("BIOSTAR Group", Qt::CaseInsensitive) != 0 &&
       manufacturer.compare("BIOSTAR", Qt::CaseInsensitive) != 0) return result;
    const std::string model = product.toUpper().toStdString();
    const bool verified = BiostarBoardPolicy::VerifiedModel(model);
    const QString dir = QCoreApplication::applicationDirPath();
    if(!verified && (!BiostarBoardPolicy::CandidateModel(model) ||
       !QFile::exists(dir + "/ENABLE-EXPERIMENTAL-BIOSTAR.txt")))
    {
        LOG_INFO("[BIOSTAR V14] Model not hardware verified; experimental candidate opt-in required");
        return result;
    }
    for(auto* bus : buses)
    {
        if(!bus || std::strcmp(bus->info.device_name, "PawnIO SMBus PIIX4 0") != 0 ||
           bus->info.pci_vendor != 0x1022 || bus->info.pci_device != 0x790B ||
           !BiostarBoardPolicy::AllowedSubsystem(model, bus->info.pci_subsystem_vendor, bus->info.pci_subsystem_device)) continue;
        BiostarVividLEDController probe(bus);
        BiostarVividLEDController::State state = {};
        bool ready = false;
        for(int attempt = 0; attempt < 3; ++attempt)
        {
            if(probe.ReadState(state) && (verified || BiostarBoardPolicy::PlausibleState(state.enable, state.effect, state.speed))) { ready = true; break; }
            LOG_WARNING("[BIOSTAR V14] State read attempt %d failed, register 0x%02X", attempt + 1, unsigned(probe.LastErrorRegister()));
            if(attempt < 2) QThread::msleep(100);
        }
        if(!ready)
        {
            LOG_WARNING("[BIOSTAR V14] State read failed or unsupported MCU state");
            continue;
        }
        unsigned fps = 30;
        QFile fps_file(dir + "/SMOOTH-FPS.txt");
        if(fps_file.open(QIODevice::ReadOnly))
        {
            bool ok = false;
            const unsigned v = fps_file.read(32).trimmed().toUInt(&ok);
            if(ok && (v == 10 || v == 20 || v == 30)) fps = v;
        }
        result.push_back(new RGBController_BiostarVividLED(bus, state, false, fps, "BIOSTAR " + model));
        LOG_INFO("[BIOSTAR V14] %s: %s; channel A only; Smooth limit %u FPS", model.c_str(), verified ? "hardware verified" : "experimental, not hardware verified", fps);
        break;
    }
    return result;
}
REGISTER_I2C_DETECTOR("BIOSTAR VIVID LED V14", DetectBiostarVividLED);
