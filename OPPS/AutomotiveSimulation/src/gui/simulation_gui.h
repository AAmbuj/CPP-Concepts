#pragma once

#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <GLFW/glfw3.h>

#include "../core/vehicle.h"
#include "../core/car.h"
#include "../core/truck.h"
#include "../core/motorcycle.h"
#include "../core/engine.h"
#include "../core/fleet_manager.h"

#include <memory>
#include <vector>
#include <string>
#include <chrono>

namespace automotive {
namespace gui {

// lobster-trace: REQ_GUI_001, REQ_GUI_002, REQ_GUI_003, REQ_GUI_004, REQ_GUI_005, REQ_OOP_006
class SimulationGUI {
public:
    SimulationGUI() : window_(nullptr), show_fleet_window_(true),
                      show_vehicle_detail_(true), show_dsa_window_(true),
                      show_oop_concepts_(true), selected_vehicle_idx_(0),
                      simulation_speed_(1.0f), simulation_running_(false) {
        initializeFleet();
    }

    bool initialize() {
        if (!glfwInit()) return false;

        // GL 3.3 + GLSL 330
        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

        window_ = glfwCreateWindow(1400, 900,
            "Automotive OOP & DSA Simulation - Dear ImGui", nullptr, nullptr);
        if (!window_) {
            glfwTerminate();
            return false;
        }

        glfwMakeContextCurrent(window_);
        glfwSwapInterval(1); // Enable vsync

        // Setup Dear ImGui context
        IMGUI_CHECKVERSION();
        ImGui::CreateContext();
        ImGuiIO& io = ImGui::GetIO();
        io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

        // Setup style
        ImGui::StyleColorsDark();
        ImGuiStyle& style = ImGui::GetStyle();
        style.WindowRounding = 5.0f;
        style.FrameRounding = 3.0f;

        // Setup Platform/Renderer backends
        ImGui_ImplGlfw_InitForOpenGL(window_, true);
        ImGui_ImplOpenGL3_Init("#version 330");

        last_time_ = std::chrono::steady_clock::now();
        return true;
    }

    void run() {
        while (!glfwWindowShouldClose(window_)) {
            glfwPollEvents();

            // Calculate delta time
            auto now = std::chrono::steady_clock::now();
            float delta = std::chrono::duration<float>(now - last_time_).count();
            last_time_ = now;

            if (simulation_running_) {
                updateSimulation(delta * simulation_speed_);
            }

            // Start the Dear ImGui frame
            ImGui_ImplOpenGL3_NewFrame();
            ImGui_ImplGlfw_NewFrame();
            ImGui::NewFrame();

            renderMenuBar();
            renderFleetWindow();
            renderVehicleDetailWindow();
            renderDSAWindow();
            renderOOPConceptsWindow();
            renderControlPanel();

            // Rendering
            ImGui::Render();
            int display_w, display_h;
            glfwGetFramebufferSize(window_, &display_w, &display_h);
            glViewport(0, 0, display_w, display_h);
            glClearColor(0.1f, 0.1f, 0.12f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT);
            ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

            glfwSwapBuffers(window_);
        }
    }

    void shutdown() {
        ImGui_ImplOpenGL3_Shutdown();
        ImGui_ImplGlfw_Shutdown();
        ImGui::DestroyContext();
        glfwDestroyWindow(window_);
        glfwTerminate();
    }

private:
    void initializeFleet() {
        // Create diverse vehicles demonstrating polymorphism
        fleet_.addVehicle(std::make_shared<Car>(
            "BMW", "M3", 2024, 280.0, Vehicle::FuelType::Petrol,
            4, Car::DriveType::RWD));

        fleet_.addVehicle(std::make_shared<Car>(
            "Tesla", "Model S", 2024, 250.0, Vehicle::FuelType::Electric,
            4, Car::DriveType::AWD));

        fleet_.addVehicle(std::make_shared<Truck>(
            "Mercedes", "Actros", 2023, 160.0, Vehicle::FuelType::Diesel,
            25000.0, 3));

        fleet_.addVehicle(std::make_shared<Motorcycle>(
            "Ducati", "Panigale V4", 2024, 300.0, Vehicle::FuelType::Petrol,
            Motorcycle::Style::Sport, 1103));

        fleet_.addVehicle(std::make_shared<Car>(
            "Porsche", "911 GT3", 2024, 318.0, Vehicle::FuelType::Petrol,
            2, Car::DriveType::RWD));

        fleet_.addVehicle(std::make_shared<Truck>(
            "Volvo", "FH16", 2023, 140.0, Vehicle::FuelType::Diesel,
            30000.0, 4));

        fleet_.addVehicle(std::make_shared<Motorcycle>(
            "Harley-Davidson", "Street Glide", 2024, 180.0, Vehicle::FuelType::Petrol,
            Motorcycle::Style::Cruiser, 1868));

        // Start engines for all vehicles
        auto vehicles = fleet_.getAllVehicles();
        for (auto& v : vehicles) {
            v->startEngine();
        }
    }

    void updateSimulation(float delta) {
        auto vehicles = fleet_.getAllVehicles();
        for (auto& v : vehicles) {
            v->update(delta);
        }
    }

    void renderMenuBar() {
        if (ImGui::BeginMainMenuBar()) {
            if (ImGui::BeginMenu("Windows")) {
                ImGui::MenuItem("Fleet Manager", nullptr, &show_fleet_window_);
                ImGui::MenuItem("Vehicle Detail", nullptr, &show_vehicle_detail_);
                ImGui::MenuItem("DSA Operations", nullptr, &show_dsa_window_);
                ImGui::MenuItem("OOP Concepts", nullptr, &show_oop_concepts_);
                ImGui::EndMenu();
            }
            if (ImGui::BeginMenu("Simulation")) {
                ImGui::MenuItem("Running", nullptr, &simulation_running_);
                ImGui::SliderFloat("Speed", &simulation_speed_, 0.1f, 10.0f);
                ImGui::EndMenu();
            }
            ImGui::EndMainMenuBar();
        }
    }

    void renderControlPanel() {
        ImGui::SetNextWindowPos(ImVec2(10, 30), ImGuiCond_FirstUseEver);
        ImGui::SetNextWindowSize(ImVec2(300, 120), ImGuiCond_FirstUseEver);

        ImGui::Begin("Simulation Control");

        if (ImGui::Button(simulation_running_ ? "Pause" : "Play")) {
            simulation_running_ = !simulation_running_;
        }
        ImGui::SameLine();
        if (ImGui::Button("Reset")) {
            fleet_.clear();
            initializeFleet();
            simulation_running_ = false;
        }

        ImGui::SliderFloat("Speed Multiplier", &simulation_speed_, 0.1f, 10.0f);

        ImGui::Text("Fleet Size: %zu | Avg Speed: %.1f km/h | Avg Fuel: %.1f%%",
                    fleet_.getSize(), fleet_.getAverageSpeed(), fleet_.getAverageFuel());
        ImGui::End();
    }

    void renderFleetWindow() {
        if (!show_fleet_window_) return;

        ImGui::SetNextWindowPos(ImVec2(10, 160), ImGuiCond_FirstUseEver);
        ImGui::SetNextWindowSize(ImVec2(680, 350), ImGuiCond_FirstUseEver);

        ImGui::Begin("Fleet Manager (Doubly Linked List)", &show_fleet_window_);

        // Fleet table
        if (ImGui::BeginTable("FleetTable", 7,
            ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg | ImGuiTableFlags_Resizable)) {

            ImGui::TableSetupColumn("#");
            ImGui::TableSetupColumn("Type");
            ImGui::TableSetupColumn("Make/Model");
            ImGui::TableSetupColumn("Speed (km/h)");
            ImGui::TableSetupColumn("Fuel (%)");
            ImGui::TableSetupColumn("State");
            ImGui::TableSetupColumn("Actions");
            ImGui::TableHeadersRow();

            auto vehicles = fleet_.getAllVehicles();
            for (size_t i = 0; i < vehicles.size(); i++) {
                auto& v = vehicles[i];
                ImGui::TableNextRow();

                ImGui::TableNextColumn();
                ImGui::Text("%zu", i);

                ImGui::TableNextColumn();
                // Color-code by type (polymorphism in action!)
                if (v->getType() == "Car") ImGui::TextColored(ImVec4(0.4f, 0.8f, 1.0f, 1.0f), "%s", v->getType().c_str());
                else if (v->getType() == "Truck") ImGui::TextColored(ImVec4(1.0f, 0.8f, 0.3f, 1.0f), "%s", v->getType().c_str());
                else ImGui::TextColored(ImVec4(0.5f, 1.0f, 0.5f, 1.0f), "%s", v->getType().c_str());

                ImGui::TableNextColumn();
                ImGui::Text("%s %s", v->getMake().c_str(), v->getModel().c_str());

                ImGui::TableNextColumn();
                // Speed bar
                float speed_ratio = static_cast<float>(v->getCurrentSpeed() / v->getMaxSpeed());
                ImGui::ProgressBar(speed_ratio, ImVec2(-1, 0),
                    (std::to_string(static_cast<int>(v->getCurrentSpeed())) + " km/h").c_str());

                ImGui::TableNextColumn();
                float fuel = static_cast<float>(v->getFuelLevel() / 100.0);
                ImVec4 fuel_color = fuel > 0.5f ? ImVec4(0, 1, 0, 1) :
                                    fuel > 0.2f ? ImVec4(1, 1, 0, 1) : ImVec4(1, 0, 0, 1);
                ImGui::PushStyleColor(ImGuiCol_PlotHistogram, fuel_color);
                ImGui::ProgressBar(fuel, ImVec2(-1, 0));
                ImGui::PopStyleColor();

                ImGui::TableNextColumn();
                ImGui::Text("%s", Vehicle::stateToString(v->getState()).c_str());

                ImGui::TableNextColumn();
                ImGui::PushID(static_cast<int>(i));
                if (ImGui::SmallButton("Select")) {
                    selected_vehicle_idx_ = static_cast<int>(i);
                }
                ImGui::PopID();
            }
            ImGui::EndTable();
        }
        ImGui::End();
    }

    void renderVehicleDetailWindow() {
        if (!show_vehicle_detail_) return;

        ImGui::SetNextWindowPos(ImVec2(700, 160), ImGuiCond_FirstUseEver);
        ImGui::SetNextWindowSize(ImVec2(400, 500), ImGuiCond_FirstUseEver);

        ImGui::Begin("Vehicle Detail (Polymorphism Demo)", &show_vehicle_detail_);

        auto vehicle = fleet_.getAt(selected_vehicle_idx_);
        if (!vehicle) {
            ImGui::Text("No vehicle selected");
            ImGui::End();
            return;
        }

        ImGui::Text("=== %s ===", vehicle->getType().c_str());
        ImGui::Separator();

        ImGui::Text("Make: %s", vehicle->getMake().c_str());
        ImGui::Text("Model: %s", vehicle->getModel().c_str());
        ImGui::Text("Year: %d", vehicle->getYear());
        ImGui::Text("Fuel Type: %s", Vehicle::fuelTypeToString(vehicle->getFuelType()).c_str());
        ImGui::Text("State: %s", Vehicle::stateToString(vehicle->getState()).c_str());
        ImGui::Text("Odometer: %.2f km", vehicle->getOdometer());

        ImGui::Separator();
        ImGui::Text("Speed: %.1f / %.1f km/h", vehicle->getCurrentSpeed(), vehicle->getMaxSpeed());
        ImGui::Text("Fuel: %.1f%%", vehicle->getFuelLevel());
        ImGui::Text("Consumption Rate: %.4f", vehicle->getFuelConsumptionRate());

        ImGui::Separator();
        ImGui::Text("--- Controls ---");

        static float accel_amount = 10.0f;
        ImGui::SliderFloat("Accel/Brake Amount", &accel_amount, 1.0f, 50.0f);

        if (ImGui::Button("Accelerate")) {
            vehicle->accelerate(accel_amount);
        }
        ImGui::SameLine();
        if (ImGui::Button("Brake")) {
            vehicle->brake(accel_amount);
        }

        if (ImGui::Button("Start Engine")) vehicle->startEngine();
        ImGui::SameLine();
        if (ImGui::Button("Stop Engine")) vehicle->stopEngine();

        if (ImGui::Button("Refuel (+25%)")) vehicle->refuel(25.0);

        // Type-specific controls (demonstrates dynamic_cast / polymorphism)
        ImGui::Separator();
        ImGui::Text("--- Type-Specific Controls ---");

        if (auto car = std::dynamic_pointer_cast<Car>(vehicle)) {
            ImGui::Text("Doors: %d | Drive: %s", car->getNumDoors(),
                       Car::driveTypeToString(car->getDriveType()).c_str());
            if (ImGui::Button(car->isTurboActive() ? "Deactivate Turbo" : "Activate Turbo")) {
                if (car->isTurboActive()) car->deactivateTurbo();
                else car->activateTurbo();
            }
        } else if (auto truck = std::dynamic_pointer_cast<Truck>(vehicle)) {
            ImGui::Text("Cargo: %.0f / %.0f kg | Axles: %d",
                       truck->getCurrentCargo(), truck->getMaxCargoWeight(), truck->getNumAxles());
            static float cargo_amount = 1000.0f;
            ImGui::SliderFloat("Cargo (kg)", &cargo_amount, 100.0f, 5000.0f);
            if (ImGui::Button("Load Cargo")) truck->loadCargo(cargo_amount);
            ImGui::SameLine();
            if (ImGui::Button("Unload Cargo")) truck->unloadCargo(cargo_amount);
            if (ImGui::Button(truck->isTrailerAttached() ? "Detach Trailer" : "Attach Trailer")) {
                if (truck->isTrailerAttached()) truck->detachTrailer();
                else truck->attachTrailer();
            }
        } else if (auto moto = std::dynamic_pointer_cast<Motorcycle>(vehicle)) {
            ImGui::Text("Style: %s | Engine: %dcc",
                       Motorcycle::styleToString(moto->getStyle()).c_str(), moto->getEngineCC());
            if (moto->isDoingWheelie()) {
                ImGui::TextColored(ImVec4(1, 0.5f, 0, 1), "DOING A WHEELIE!");
            }
        }

        ImGui::End();
    }

    void renderDSAWindow() {
        if (!show_dsa_window_) return;

        ImGui::SetNextWindowPos(ImVec2(10, 520), ImGuiCond_FirstUseEver);
        ImGui::SetNextWindowSize(ImVec2(680, 370), ImGuiCond_FirstUseEver);

        ImGui::Begin("DSA Operations (Data Structures & Algorithms)", &show_dsa_window_);

        ImGui::Text("Fleet stored as: DOUBLY LINKED LIST");
        ImGui::Text("Size: %zu nodes", fleet_.getSize());
        ImGui::Separator();

        // Linked List visualization
        ImGui::Text("Linked List Visualization:");
        ImGui::BeginChild("LinkedListViz", ImVec2(0, 80), true, ImGuiWindowFlags_HorizontalScrollbar);
        auto vehicles = fleet_.getAllVehicles();
        for (size_t i = 0; i < vehicles.size(); i++) {
            if (i > 0) {
                ImGui::SameLine();
                ImGui::Text("<->");
                ImGui::SameLine();
            }
            bool is_selected = (static_cast<int>(i) == selected_vehicle_idx_);
            if (is_selected) ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.2f, 0.7f, 0.2f, 1.0f));

            std::string label = vehicles[i]->getMake().substr(0, 3) + "\n" +
                               std::to_string(static_cast<int>(vehicles[i]->getCurrentSpeed()));
            if (ImGui::Button(label.c_str(), ImVec2(50, 50))) {
                selected_vehicle_idx_ = static_cast<int>(i);
            }
            if (is_selected) ImGui::PopStyleColor();
        }
        ImGui::EndChild();

        ImGui::Separator();
        ImGui::Text("--- Operations ---");

        // Add vehicle
        if (ImGui::CollapsingHeader("Add Vehicle (Insert Operation)")) {
            static int add_type = 0;
            ImGui::RadioButton("Car", &add_type, 0); ImGui::SameLine();
            ImGui::RadioButton("Truck", &add_type, 1); ImGui::SameLine();
            ImGui::RadioButton("Motorcycle", &add_type, 2);

            static bool add_front = false;
            ImGui::Checkbox("Insert at Front (O(1))", &add_front);

            if (ImGui::Button("Add Vehicle")) {
                std::shared_ptr<Vehicle> new_vehicle;
                switch (add_type) {
                    case 0:
                        new_vehicle = std::make_shared<Car>("Audi", "RS7", 2024, 305.0,
                            Vehicle::FuelType::Petrol, 4, Car::DriveType::AWD);
                        break;
                    case 1:
                        new_vehicle = std::make_shared<Truck>("MAN", "TGX", 2023, 150.0,
                            Vehicle::FuelType::Diesel, 20000.0, 3);
                        break;
                    case 2:
                        new_vehicle = std::make_shared<Motorcycle>("Kawasaki", "ZX-10R", 2024, 299.0,
                            Vehicle::FuelType::Petrol, Motorcycle::Style::Sport, 998);
                        break;
                }
                if (new_vehicle) {
                    new_vehicle->startEngine();
                    if (add_front) fleet_.addVehicleFront(new_vehicle);
                    else fleet_.addVehicle(new_vehicle);
                }
            }
        }

        // Remove vehicle
        if (ImGui::CollapsingHeader("Remove Vehicle (Delete Operation - O(n))")) {
            static int remove_idx = 0;
            ImGui::InputInt("Index to Remove", &remove_idx);
            if (ImGui::Button("Remove")) {
                if (remove_idx >= 0 && static_cast<size_t>(remove_idx) < fleet_.getSize()) {
                    fleet_.removeVehicle(remove_idx);
                    if (selected_vehicle_idx_ >= static_cast<int>(fleet_.getSize())) {
                        selected_vehicle_idx_ = std::max(0, static_cast<int>(fleet_.getSize()) - 1);
                    }
                }
            }
        }

        // Sorting
        if (ImGui::CollapsingHeader("Sorting Algorithms")) {
            if (ImGui::Button("Bubble Sort by Speed (O(n^2))")) {
                fleet_.bubbleSortBySpeed();
            }
            ImGui::SameLine();
            if (ImGui::Button("Insertion Sort by Fuel (O(n^2))")) {
                fleet_.insertionSortByFuel();
            }
        }

        // Search
        if (ImGui::CollapsingHeader("Search (Linear - O(n))")) {
            static char search_buf[64] = "BMW";
            ImGui::InputText("Search Make", search_buf, sizeof(search_buf));
            if (ImGui::Button("Search")) {
                auto results = fleet_.searchByMake(search_buf);
                search_results_count_ = static_cast<int>(results.size());
            }
            ImGui::Text("Results found: %d", search_results_count_);
        }

        // Stack/Queue operations
        if (ImGui::CollapsingHeader("Stack & Queue Operations")) {
            ImGui::Text("Stack (LIFO): push/pop from front");
            ImGui::Text("Queue (FIFO): enqueue at back, dequeue from front");

            if (ImGui::Button("Push (Stack)")) {
                auto v = std::make_shared<Car>("Stack", "Car", 2024, 200.0,
                    Vehicle::FuelType::Petrol, 4, Car::DriveType::FWD);
                v->startEngine();
                fleet_.push(v);
            }
            ImGui::SameLine();
            if (ImGui::Button("Pop (Stack)")) {
                fleet_.pop();
            }
            ImGui::SameLine();
            if (ImGui::Button("Enqueue (Queue)")) {
                auto v = std::make_shared<Car>("Queue", "Car", 2024, 200.0,
                    Vehicle::FuelType::Electric, 4, Car::DriveType::AWD);
                v->startEngine();
                fleet_.enqueue(v);
            }
            ImGui::SameLine();
            if (ImGui::Button("Dequeue (Queue)")) {
                fleet_.dequeue();
            }
        }

        ImGui::End();
    }

    void renderOOPConceptsWindow() {
        if (!show_oop_concepts_) return;

        ImGui::SetNextWindowPos(ImVec2(700, 670), ImGuiCond_FirstUseEver);
        ImGui::SetNextWindowSize(ImVec2(400, 220), ImGuiCond_FirstUseEver);

        ImGui::Begin("OOP Concepts Demonstrated", &show_oop_concepts_);

        ImGui::TextColored(ImVec4(1, 0.8f, 0, 1), "1. ABSTRACTION");
        ImGui::BulletText("Vehicle is abstract (pure virtual functions)");
        ImGui::BulletText("Cannot instantiate Vehicle directly");

        ImGui::TextColored(ImVec4(0.4f, 0.8f, 1, 1), "2. ENCAPSULATION");
        ImGui::BulletText("Private members with public getters/setters");
        ImGui::BulletText("Internal state hidden from outside");

        ImGui::TextColored(ImVec4(0.5f, 1, 0.5f, 1), "3. INHERITANCE");
        ImGui::BulletText("Car, Truck, Motorcycle inherit from Vehicle");
        ImGui::BulletText("Code reuse + specialization");

        ImGui::TextColored(ImVec4(1, 0.5f, 1, 1), "4. POLYMORPHISM");
        ImGui::BulletText("Same interface (accelerate/brake), different behavior");
        ImGui::BulletText("dynamic_cast for type-specific operations");

        ImGui::TextColored(ImVec4(1, 0.6f, 0.3f, 1), "5. COMPOSITION");
        ImGui::BulletText("Engine class composed into vehicles (HAS-A)");
        ImGui::BulletText("FleetManager HAS-A linked list of vehicles");

        ImGui::End();
    }

    GLFWwindow* window_;
    FleetManager fleet_;

    bool show_fleet_window_;
    bool show_vehicle_detail_;
    bool show_dsa_window_;
    bool show_oop_concepts_;

    int selected_vehicle_idx_;
    float simulation_speed_;
    bool simulation_running_;
    int search_results_count_ = 0;

    std::chrono::steady_clock::time_point last_time_;
};

} // namespace gui
} // namespace automotive
