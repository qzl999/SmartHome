

#ifndef PROJECT1_LIGHT_H
#define PROJECT1_LIGHT_H

#include <stdexcept>
#include <string>
#include <memory>
#include "SmartDevice.h"

class Light : public SmartDevice {
private:
    int brightness_;

public:
    Light(std::string name, int power = 60)
        : SmartDevice(std::move(name), DeviceType::Light, power), brightness_(0) {}

    void turnOn() override {
        SmartDevice::turnOn();
        brightness_ = 100;
    }

    void turnOff() override {
        SmartDevice::turnOff();
        brightness_ = 0;
    }

    void setBrightness(int level) {
        if (level < 0 || level > 100) {
            throw std::out_of_range("Brightness must be between 0 and 100");
        }
        brightness_ = level;
        is_on_ = (level > 0);
    }

    int getBrightness() const { return brightness_; }

    std::string getStatus() const override {
        return SmartDevice::getStatus() + ", brightness: " + std::to_string(brightness_) + "%";
    }

    std::shared_ptr<SmartDevice> clone() const override {
        return std::make_shared<Light>(*this);
    }
};

#endif