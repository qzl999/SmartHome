

#ifndef PROJECT1_DEVICETYPE_H
#define PROJECT1_DEVICETYPE_H

#pragma once
#include <string_view>

enum class DeviceType {
    Light,
    Thermostat,
    Camera,
    MotionSensor,
    SmartPlug,
    Fan,
    DoorLock,
    SmokeSensor
};

constexpr std::string_view deviceTypeToString(DeviceType type) {
    switch (type) {
        case DeviceType::Light: return "Light";
        case DeviceType::Thermostat: return "Thermostat";
        case DeviceType::Camera: return "Camera";
        case DeviceType::MotionSensor: return "MotionSensor";
        case DeviceType::SmartPlug: return "SmartPlug";
        case DeviceType::Fan: return "Fan";
        case DeviceType::DoorLock: return "DoorLock";
        case DeviceType::SmokeSensor: return "SmokeSensor";
        default: return "Unknown";
    }
}

#endif