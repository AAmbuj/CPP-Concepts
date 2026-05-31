#pragma once

#include "vehicle.h"
#include <functional>

namespace automotive {

// ============================================================
// OOP Concept: COMPOSITION + DESIGN PATTERN (Observer)
// Engine is composed into vehicles, demonstrating HAS-A relationship
// lobster-trace: REQ_OOP_005
// Also demonstrates the Interface Segregation Principle
// ============================================================
class Engine {
public:
    enum class Type { Inline4, V6, V8, V12, Electric, Flat6 };

    Engine(Type type, double horsepower, double torque)
        : type_(type), horsepower_(horsepower), torque_(torque),
          rpm_(0), temperature_(20.0), running_(false) {}

    void start() {
        if (!running_) {
            running_ = true;
            rpm_ = 800; // idle RPM
            temperature_ = 20.0;
        }
    }

    void stop() {
        running_ = false;
        rpm_ = 0;
    }

    void rev(double throttle_percent) {
        if (!running_) return;
        double max_rpm = getMaxRPM();
        rpm_ = 800 + (max_rpm - 800) * (throttle_percent / 100.0);
        temperature_ += throttle_percent * 0.01;
        if (temperature_ > 120.0) temperature_ = 120.0;
    }

    void coolDown(double amount) {
        temperature_ = std::max(20.0, temperature_ - amount);
    }

    // Getters
    Type getType() const { return type_; }
    double getHorsepower() const { return horsepower_; }
    double getTorque() const { return torque_; }
    double getRPM() const { return rpm_; }
    double getTemperature() const { return temperature_; }
    bool isRunning() const { return running_; }

    double getMaxRPM() const {
        switch (type_) {
            case Type::Inline4: return 8000;
            case Type::V6: return 7000;
            case Type::V8: return 6500;
            case Type::V12: return 8500;
            case Type::Electric: return 20000;
            case Type::Flat6: return 9000;
        }
        return 6000;
    }

    static std::string typeToString(Type t) {
        switch (t) {
            case Type::Inline4: return "Inline-4";
            case Type::V6: return "V6";
            case Type::V8: return "V8";
            case Type::V12: return "V12";
            case Type::Electric: return "Electric Motor";
            case Type::Flat6: return "Flat-6";
        }
        return "Unknown";
    }

private:
    Type type_;
    double horsepower_;
    double torque_;
    double rpm_;
    double temperature_;
    bool running_;
};

} // namespace automotive
