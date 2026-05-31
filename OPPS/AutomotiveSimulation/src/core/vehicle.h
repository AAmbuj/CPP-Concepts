#pragma once

#include <string>
#include <iostream>
#include <sstream>

namespace automotive {

// ============================================================
// OOP Concept: ABSTRACTION & ENCAPSULATION
// Abstract base class - cannot be instantiated directly
// Encapsulates common vehicle properties with private members
// lobster-trace: REQ_OOP_001, REQ_OOP_002
// ============================================================
class Vehicle {
public:
    enum class FuelType { Petrol, Diesel, Electric, Hybrid };
    enum class State { Parked, Idle, Moving, Accelerating, Braking };

    Vehicle(const std::string& make, const std::string& model, int year,
            double max_speed, FuelType fuel_type)
        : make_(make), model_(model), year_(year),
          max_speed_(max_speed), fuel_type_(fuel_type),
          current_speed_(0.0), fuel_level_(100.0),
          state_(State::Parked), odometer_(0.0) {}

    // Pure virtual functions - ABSTRACTION
    virtual void accelerate(double amount) = 0;
    virtual void brake(double amount) = 0;
    virtual double getFuelConsumptionRate() const = 0;
    virtual std::string getType() const = 0;
    virtual ~Vehicle() = default;

    // POLYMORPHISM - virtual functions that can be overridden
    virtual std::string getInfo() const {
        std::ostringstream oss;
        oss << getType() << ": " << year_ << " " << make_ << " " << model_
            << " | Speed: " << current_speed_ << "/" << max_speed_
            << " km/h | Fuel: " << fuel_level_ << "%";
        return oss.str();
    }

    virtual void update(double delta_time) {
        if (state_ == State::Moving || state_ == State::Accelerating) {
            odometer_ += current_speed_ * (delta_time / 3600.0);
            fuel_level_ -= getFuelConsumptionRate() * delta_time;
            if (fuel_level_ <= 0.0) {
                fuel_level_ = 0.0;
                current_speed_ = 0.0;
                state_ = State::Parked;
            }
        }
    }

    // ENCAPSULATION - controlled access via getters
    const std::string& getMake() const { return make_; }
    const std::string& getModel() const { return model_; }
    int getYear() const { return year_; }
    double getMaxSpeed() const { return max_speed_; }
    double getCurrentSpeed() const { return current_speed_; }
    double getFuelLevel() const { return fuel_level_; }
    double getOdometer() const { return odometer_; }
    State getState() const { return state_; }
    FuelType getFuelType() const { return fuel_type_; }

    void refuel(double amount) {
        fuel_level_ = std::min(100.0, fuel_level_ + amount);
    }

    void startEngine() {
        if (state_ == State::Parked && fuel_level_ > 0) {
            state_ = State::Idle;
        }
    }

    void stopEngine() {
        if (current_speed_ == 0.0) {
            state_ = State::Parked;
        }
    }

    static std::string fuelTypeToString(FuelType ft) {
        switch (ft) {
            case FuelType::Petrol: return "Petrol";
            case FuelType::Diesel: return "Diesel";
            case FuelType::Electric: return "Electric";
            case FuelType::Hybrid: return "Hybrid";
        }
        return "Unknown";
    }

    static std::string stateToString(State s) {
        switch (s) {
            case State::Parked: return "Parked";
            case State::Idle: return "Idle";
            case State::Moving: return "Moving";
            case State::Accelerating: return "Accelerating";
            case State::Braking: return "Braking";
        }
        return "Unknown";
    }

protected:
    // Protected members accessible by derived classes
    std::string make_;
    std::string model_;
    int year_;
    double max_speed_;
    FuelType fuel_type_;
    double current_speed_;
    double fuel_level_;
    State state_;
    double odometer_;
};

} // namespace automotive
