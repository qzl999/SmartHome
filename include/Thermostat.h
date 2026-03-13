

#ifndef PROJECT1_THERMOSTAT_H
#define PROJECT1_THERMOSTAT_H

#include <stdexcept>
#include <string>
#include <memory>
#include <optional>
#include "SmartDevice.h"

class Thermostat : public SmartDevice {
private:
    double current_temperature_;
    double target_temperature_;
    bool is_heating_;

public:
    Thermostat(std::string name, double initial_temp = 20.0, int power = 2000)
        : SmartDevice(std::move(name), DeviceType::Thermostat, power)
        , current_temperature_(initial_temp)
        , target_temperature_(initial_temp)
        , is_heating_(false) {}

    void setTargetTemperature(double temp) {
        if (temp < 5.0 || temp > 35.0) {
            throw std::out_of_range("Temperature must be between 5°C and 35°C");
        }
        target_temperature_ = temp;
        updateHeatingState();
    }

    double getTargetTemperature() const { return target_temperature_; }
    double getCurrentTemperature() const { return current_temperature_; }


    void updateTemperature(double new_temp) {
        current_temperature_ = new_temp;
        updateHeatingState();
    }

    std::optional<bool> isHeating() const {
        if (!is_on_) return std::nullopt;
        return is_heating_;
    }

    void turnOn() override {
        SmartDevice::turnOn();
        updateHeatingState();
    }

    void turnOff() override {
        SmartDevice::turnOff();
        is_heating_ = false;
    }

    std::string getStatus() const override {
        return SmartDevice::getStatus() +
               ", current: " + std::to_string(current_temperature_) + "°C" +
               ", target: " + std::to_string(target_temperature_) + "°C" +
               (is_heating_ ? " (HEATING)" : "");
    }

    std::shared_ptr<SmartDevice> clone() const override {
        return std::make_shared<Thermostat>(*this);
    }

private:
    void updateHeatingState() {
        if (is_on_) {
            is_heating_ = (current_temperature_ < target_temperature_ - 0.5);
        }
    }
};

#endif