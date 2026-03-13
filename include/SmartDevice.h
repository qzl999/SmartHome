

#ifndef PROJECT1_SMARTDEVICE_H
#define PROJECT1_SMARTDEVICE_H

#include <string>
#include <memory>
#include <utility>
#include "DeviceType.h"

class SmartDevice : public std::enable_shared_from_this<SmartDevice> {
protected:
    std::string name_;
    bool is_on_;
    DeviceType type_;
    int power_consumption_;

public:
    SmartDevice(std::string name, DeviceType type, int power = 0)
        : name_(std::move(name)), is_on_(false), type_(type), power_consumption_(power) {}

    virtual ~SmartDevice() = default;


    SmartDevice(const SmartDevice&) = default;
    SmartDevice& operator=(const SmartDevice&) = default;


    SmartDevice(SmartDevice&&) = default;
    SmartDevice& operator=(SmartDevice&&) = default;


    virtual void turnOn() { is_on_ = true; }
    virtual void turnOff() { is_on_ = false; }
    virtual std::string getStatus() const {
        return name_ + " is " + (is_on_ ? "ON" : "OFF");
    }


    const std::string& getName() const { return name_; }
    bool isOn() const { return is_on_; }
    DeviceType getType() const { return type_; }
    int getPowerConsumption() const { return is_on_ ? power_consumption_ : 0; }


    virtual std::shared_ptr<SmartDevice> clone() const = 0;
};

#endif