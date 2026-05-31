#pragma once

#include "vehicle.h"
#include <vector>
#include <memory>
#include <algorithm>
#include <functional>
#include <list>

namespace automotive {

// ============================================================
// DSA Concepts: Linked List, Sorting, Searching, Iterator Pattern
// Fleet Manager uses various data structures to manage vehicles
// lobster-trace: REQ_DSA_001, REQ_DSA_002, REQ_DSA_003, REQ_DSA_004, REQ_DSA_005, REQ_DSA_006, REQ_DSA_007
// ============================================================
class FleetManager {
public:
    // ---- LINKED LIST NODE ----
    struct FleetNode {
        std::shared_ptr<Vehicle> vehicle;
        FleetNode* next;
        FleetNode* prev;

        FleetNode(std::shared_ptr<Vehicle> v)
            : vehicle(std::move(v)), next(nullptr), prev(nullptr) {}
    };

    FleetManager() : head_(nullptr), tail_(nullptr), size_(0) {}

    ~FleetManager() {
        clear();
    }

    // ---- LINKED LIST OPERATIONS ----

    // Insert at end - O(1)
    void addVehicle(std::shared_ptr<Vehicle> vehicle) {
        auto* node = new FleetNode(std::move(vehicle));
        if (!head_) {
            head_ = tail_ = node;
        } else {
            tail_->next = node;
            node->prev = tail_;
            tail_ = node;
        }
        size_++;
    }

    // Insert at front - O(1)
    void addVehicleFront(std::shared_ptr<Vehicle> vehicle) {
        auto* node = new FleetNode(std::move(vehicle));
        if (!head_) {
            head_ = tail_ = node;
        } else {
            node->next = head_;
            head_->prev = node;
            head_ = node;
        }
        size_++;
    }

    // Remove by index - O(n)
    bool removeVehicle(size_t index) {
        if (index >= size_) return false;

        FleetNode* current = head_;
        for (size_t i = 0; i < index; i++) {
            current = current->next;
        }

        if (current->prev) current->prev->next = current->next;
        else head_ = current->next;

        if (current->next) current->next->prev = current->prev;
        else tail_ = current->prev;

        delete current;
        size_--;
        return true;
    }

    // Search by make - O(n) Linear Search
    std::vector<std::shared_ptr<Vehicle>> searchByMake(const std::string& make) const {
        std::vector<std::shared_ptr<Vehicle>> results;
        FleetNode* current = head_;
        while (current) {
            if (current->vehicle->getMake() == make) {
                results.push_back(current->vehicle);
            }
            current = current->next;
        }
        return results;
    }

    // ---- SORTING ALGORITHMS ----

    // Bubble Sort by speed - O(n^2) - demonstrates simple sorting
    void bubbleSortBySpeed() {
        if (size_ <= 1) return;

        bool swapped;
        do {
            swapped = false;
            FleetNode* current = head_;
            while (current && current->next) {
                if (current->vehicle->getCurrentSpeed() > current->next->vehicle->getCurrentSpeed()) {
                    std::swap(current->vehicle, current->next->vehicle);
                    swapped = true;
                }
                current = current->next;
            }
        } while (swapped);
    }

    // Sort by fuel level using insertion sort - O(n^2)
    void insertionSortByFuel() {
        if (size_ <= 1) return;

        FleetNode* current = head_->next;
        while (current) {
            FleetNode* next = current->next;
            auto key = current->vehicle;

            FleetNode* j = current->prev;
            while (j && j->vehicle->getFuelLevel() > key->getFuelLevel()) {
                j->next->vehicle = j->vehicle;
                j = j->prev;
            }

            if (j) j->next->vehicle = key;
            else head_->vehicle = key;

            current = next;
        }
    }

    // ---- STACK OPERATIONS (using the list as a stack) ----
    void push(std::shared_ptr<Vehicle> vehicle) {
        addVehicleFront(std::move(vehicle));
    }

    std::shared_ptr<Vehicle> pop() {
        if (!head_) return nullptr;
        auto vehicle = head_->vehicle;
        removeVehicle(0);
        return vehicle;
    }

    std::shared_ptr<Vehicle> peek() const {
        return head_ ? head_->vehicle : nullptr;
    }

    // ---- QUEUE OPERATIONS (using the list as a queue) ----
    void enqueue(std::shared_ptr<Vehicle> vehicle) {
        addVehicle(std::move(vehicle));
    }

    std::shared_ptr<Vehicle> dequeue() {
        return pop(); // Remove from front
    }

    // ---- UTILITY ----
    size_t getSize() const { return size_; }
    bool isEmpty() const { return size_ == 0; }

    std::shared_ptr<Vehicle> getAt(size_t index) const {
        if (index >= size_) return nullptr;
        FleetNode* current = head_;
        for (size_t i = 0; i < index; i++) {
            current = current->next;
        }
        return current->vehicle;
    }

    // Get all vehicles as vector (for display)
    std::vector<std::shared_ptr<Vehicle>> getAllVehicles() const {
        std::vector<std::shared_ptr<Vehicle>> vehicles;
        vehicles.reserve(size_);
        FleetNode* current = head_;
        while (current) {
            vehicles.push_back(current->vehicle);
            current = current->next;
        }
        return vehicles;
    }

    // Total fleet statistics
    double getAverageSpeed() const {
        if (size_ == 0) return 0.0;
        double total = 0.0;
        FleetNode* current = head_;
        while (current) {
            total += current->vehicle->getCurrentSpeed();
            current = current->next;
        }
        return total / size_;
    }

    double getAverageFuel() const {
        if (size_ == 0) return 0.0;
        double total = 0.0;
        FleetNode* current = head_;
        while (current) {
            total += current->vehicle->getFuelLevel();
            current = current->next;
        }
        return total / size_;
    }

    void clear() {
        while (head_) {
            FleetNode* temp = head_;
            head_ = head_->next;
            delete temp;
        }
        tail_ = nullptr;
        size_ = 0;
    }

private:
    FleetNode* head_;
    FleetNode* tail_;
    size_t size_;
};

} // namespace automotive
