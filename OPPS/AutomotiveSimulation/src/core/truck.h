#pragma once

#include "vehicle.h"

namespace automotive {

// ============================================================
// OOP Concept: INHERITANCE + unique behavior
// Truck extends Vehicle with cargo management
// lobster-trace: REQ_OOP_003, REQ_OOP_004
// ============================================================
class Truck : public Vehicle {
public:
    Truck(const std::string& make, const std::string& model, int year,
          double max_speed, FuelType fuel_type,
          double max_cargo_weight, int num_axles)
        : Vehicle(make, model, year, max_speed, fuel_type),
          max_cargo_weight_(max_cargo_weight), current_cargo_(0.0),
          num_axles_(num_axles), trailer_attached_(false) {}

    void accelerate(double amount) override {
        if (state_ == State::Parked) return;
        if (fuel_level_ <= 0) return;

        // Heavier cargo = slower acceleration
        double load_factor = 1.0 - (current_cargo_ / max_cargo_weight_) * 0.6;
        double effective_amount = amount * load_factor;
        current_speed_ = std::min(max_speed_, current_speed_ + effective_amount);
        state_ = (current_speed_ > 0) ? State::Accelerating : State::Idle;
    }

    void brake(double amount) override {
        // Heavier cargo = longer braking distance (less effective braking)
        double load_factor = 1.0 - (current_cargo_ / max_cargo_weight_) * 0.3;
        current_speed_ = std::max(0.0, current_speed_ - amount * load_factor);
        state_ = (current_speed_ > 0) ? State::Braking : State::Idle;
    }

    double getFuelConsumptionRate() const override {
        double base_rate = 0.12; // Trucks consume more fuel
        double load_multiplier = 1.0 + (current_cargo_ / max_cargo_weight_) * 0.8;
        return base_rate * load_multiplier * (current_speed_ / max_speed_);
    }

    std::string getType() const override { return "Truck"; }

    std::string getInfo() const override {
        std::string info = Vehicle::getInfo();
        info += " | Cargo: " + std::to_string(static_cast<int>(current_cargo_))
              + "/" + std::to_string(static_cast<int>(max_cargo_weight_)) + " kg";
        info += " | Axles: " + std::to_string(num_axles_);
        if (trailer_attached_) info += " [TRAILER]";
        return info;
    }

    // Truck-specific methods
    bool loadCargo(double weight) {
        if (current_cargo_ + weight <= max_cargo_weight_) {
            current_cargo_ += weight;
            return true;
        }
        return false;
    }

    double unloadCargo(double weight) {
        double unloaded = std::min(weight, current_cargo_);
        current_cargo_ -= unloaded;
        return unloaded;
    }

    void attachTrailer() { trailer_attached_ = true; max_cargo_weight_ *= 1.5; }
    void detachTrailer() { trailer_attached_ = false; max_cargo_weight_ /= 1.5; }

    double getCurrentCargo() const { return current_cargo_; }
    double getMaxCargoWeight() const { return max_cargo_weight_; }
    int getNumAxles() const { return num_axles_; }
    bool isTrailerAttached() const { return trailer_attached_; }

private:
    double max_cargo_weight_;
    double current_cargo_;
    int num_axles_;
    bool trailer_attached_;
};

} // namespace automotive
