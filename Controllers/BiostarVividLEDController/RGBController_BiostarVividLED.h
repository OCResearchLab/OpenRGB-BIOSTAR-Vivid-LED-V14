// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once
#include "RGBController.h"
#include "BiostarVividLEDController.h"
#include "BiostarSmoothRGB.h"
#include <chrono>
#include <condition_variable>
#include <mutex>
#include <thread>
class RGBController_BiostarVividLED : public RGBController
{
public:
    RGBController_BiostarVividLED(i2c_smbus_interface* bus, const BiostarVividLEDController::State& state,
                                  bool channel_b = false, unsigned fps = 30, const std::string& board_name = "BIOSTAR A620MP-E PRO");
    ~RGBController_BiostarVividLED() override;
private:
    BiostarVividLEDController controller;
    std::mutex animation_mutex;
    std::condition_variable animation_cv;
    std::thread animation_thread;
    bool stopping = false, running = false;
    bool direct_ready = false, direct_pending = false;
    unsigned direct_errors = 0;
    BiostarSmoothRGB::Color direct_color = {};
    static constexpr int direct_index = 13;
    unsigned generation = 0, fps = 30;
    int animation_effect = 10;
    double period = 6.0;
    BiostarSmoothRGB::Color palette[3] = {};
    std::chrono::steady_clock::time_point epoch;
    void AnimationLoop();
    void DeviceUpdateLEDs() override;
    void DeviceUpdateZoneLEDs(int zone) override;
    void DeviceUpdateSingleLED(int led) override;
    void DeviceUpdateMode() override;
};
