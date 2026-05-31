#include "simulation_gui.h"
#include <iostream>

int main() {
    std::cout << "=== Automotive OOP & DSA Simulation ===" << std::endl;
    std::cout << "Demonstrating: Abstraction, Encapsulation, Inheritance, Polymorphism, Composition" << std::endl;
    std::cout << "DSA: Doubly Linked List, Sorting (Bubble/Insertion), Stack, Queue, Search" << std::endl;
    std::cout << std::endl;

    automotive::gui::SimulationGUI app;

    if (!app.initialize()) {
        std::cerr << "Failed to initialize GUI. Ensure X11/OpenGL is available." << std::endl;
        return 1;
    }

    std::cout << "GUI initialized successfully. Close the window to exit." << std::endl;
    app.run();
    app.shutdown();

    return 0;
}
