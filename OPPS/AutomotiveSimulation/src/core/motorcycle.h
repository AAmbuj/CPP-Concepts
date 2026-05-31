#pragma once

#include "vehicle.h"

namespace automotive {

// ============================================================
// OOP Concept: INHERITANCE + POLYMORPHISM
// Motorcycle demonstrates different behavior for same interface
// lobster-trace: REQ_OOP_003, REQ_OOP_004
// ============================================================
class Motorcycle : public Vehicle {
public:
    enum class Style { Sport, Cruiser, Touring, OffRoad };

    Motorcycle(const std::string& make, const std::string& model, int year,
               double max_speed, FuelType fuel_type, Style style, int engine_cc)
        : Vehicle(make, model, year, max_speed, fuel_type),
          style_(style), engine_cc_(engine_cc), wheelie_(false) {}

    void accelerate(double amount) override {
        if (state_ == State::Parked) return;
        if (fuel_level_ <= 0) return;

        // Motorcycles accelerate faster (lighter weight)
        double style_factor = (style_ == Style::Sport) ? 1.8 : 1.3;
        current_speed_ = std::min(max_speed_, current_speed_ + amount * style_factor);
        state_ = (current_speed_ > 0) ? State::Accelerating : State::Idle;

        // Wheelie at high acceleration
        if (amount > 20.0 && current_speed_ > 60.0) {
            wheelie_ = true;
        }
    }

    void brake(double amount) override {
        current_speed_ = std::max(0.0, current_speed_ - amount * 1.2);
        state_ = (current_speed_ > 0) ? State::Braking : State::Idle;
        wheelie_ = false;
    }

    double getFuelConsumptionRate() const override {
        double base_rate = 0.03; // Motorcycles are fuel efficient
        if (style_ == Style::Sport) base_rate *= 1.4;
        return base_rate * (current_speed_ / max_speed_);
    }

    std::string getType() const override { return "Motorcycle"; }

    std::string getInfo() const override {
        std::string info = Vehicle::getInfo();
        info += " | Style: " + styleToString(style_);
        info += " | " + std::to_string(engine_cc_) + "cc";
        if (wheelie_) info += " [WHEELIE!]";
        return info;
    }

    // Motorcycle-specific
    Style getStyle() const { return style_; }
    int getEngineCC() const { return engine_cc_; }
    bool isDoingWheelie() const { return wheelie_; }

    static std::string styleToString(Style s) {
        switch (s) {
            case Style::Sport: return "Sport";
            case Style::Cruiser: return "Cruiser";
            case Style::Touring: return "Touring";
            case Style::OffRoad: return "Off-Road";
        }
        return "Unknown";
    }

private:
    Style style_;
    int engine_cc_;
    bool wheelie_;
};

} // namespace automotive
