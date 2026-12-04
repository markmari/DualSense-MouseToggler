#include "device/dualsense_device.hpp"

#include <chrono>
#include <iomanip>
#include <iostream>
#include <thread>

int main() {
    std::cout << "Ricerca DualSense via Bluetooth...\n";

    ds::device::DualSenseDevice controller;
    if (!controller.connect()) {
        std::cerr << "Nessun DualSense trovato. Assicurati che sia acceso e associato via Bluetooth.\n";
        return 1;
    }

    std::cout << "DualSense connesso! Modalita: "
              << (controller.is_bluetooth() ? "Bluetooth (Report 0x31)" : "USB") << "\n";

    if (controller.set_lightbar(0, 220, 255)) {
        std::cout << "Barra LED impostata su Ciano.\n";
    }

    std::cout << "Muovi gli stick o premi Create + Options (Ctrl+C per uscire)...\n\n";

    ds::device::DualSenseState state{};
    while (controller.is_connected()) {
        if (controller.poll(state, 16)) {
            std::cout << "\rLS: (" << std::setw(3) << static_cast<int>(state.left_stick_x) << ", "
                      << std::setw(3) << static_cast<int>(state.left_stick_y) << ") | "
                      << "Create: " << (state.create ? "ON " : "off") << " | "
                      << "Options: " << (state.options ? "ON " : "off") << " | "
                      << "Touchpad: " << (state.touchpad_click ? "ON " : "off") << "   "
                      << std::flush;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(2));
    }

    std::cout << "\nController disconnesso.\n";
    return 0;
}