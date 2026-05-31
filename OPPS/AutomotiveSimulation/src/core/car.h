#pragma once

#include "vehicle.h"

namespace automotive {

// ============================================================
// OOP Concept: INHERITANCE
// Car inherits from Vehicle and adds car-specific features
// lobster-trace: REQ_OOP_003, REQ_OOP_004
// ============================================================
class Car : public Vehicle {
public:
    enum class DriveType { FWD, RWD, AWD };

    Car(const std::string& make, const std::string& model, int year,
        double max_speed, FuelType fuel_type, int num_doors, DriveType drive_type)
        : Vehicle(make, model, year, max_speed, fuel_type),
          num_doors_(num_doors), drive_type_(drive_type),
          turbo_active_(false) {}

    // POLYMORPHISM - override virtual functions
    void accelerate(double amount) override {
        if (state_ == State::Parked) return;
        if (fuel_level_ <= 0) return;

        double effective_amount = turbo_active_ ? amount * 1.5 : amount;
        current_speed_ = std::min(max_speed_, current_speed_ + effective_amount);
        state_ = (current_speed_ > 0) ? State::Accelerating : State::Idle;
    }

    void brake(double amount) override {
        current_speed_ = std::max(0.0, current_speed_ - amount);
        state_ = (current_speed_ > 0) ? State::Braking : State::Idle;
    }

    double getFuelConsumptionRate() const override {
        double base_rate = 0.05;
        if (turbo_active_) base_rate *= 1.8;
        return base_rate * (current_speed_ / max_speed_);
    }

    std::string getType() const override { return "Car"; }

    std::string getInfo() const override {
        std::string info = Vehicle::getInfo();
        info += " | Doors: " + std::to_string(num_doors_);
        info += " | Drive: " + driveTypeToString(drive_type_);
        if (turbo_active_) info += " [TURBO]";
        return info;
    }

    // Car-specific methods
    void activateTurbo() { turbo_active_ = true; }
    void deactivateTurbo() { turbo_active_ = false; }
    bool isTurboActive() const { return turbo_active_; }
    int getNumDoors() const { return num_doors_; }
    DriveType getDriveType() const { return drive_type_; }

    static std::string driveTypeToString(DriveType dt) {
        switch (dt) {
            case DriveType::FWD: return "FWD";
            case DriveType::RWD: return "RWD";
            case DriveType::AWD: return "AWD";
        }
        return "Unknown";
    }

private:
    int num_doors_;
    DriveType drive_type_;
    bool turbo_active_;
};

} // namespace automotive
