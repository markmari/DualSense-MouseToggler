#pragma once

#include "device/dualsense_state.hpp"

#include <cstdint>
#include <hidapi.h>

namespace ds::device {

class DualSenseDevice {
public:
    static constexpr uint16_t kSonyVendorId = 0x054C;
    static constexpr uint16_t kDualSenseProductId = 0x0CE6;
    static constexpr uint16_t kDualSenseEdgeProductId = 0x0DF2;

    DualSenseDevice();
    ~DualSenseDevice();

    DualSenseDevice(const DualSenseDevice&) = delete;
    DualSenseDevice& operator=(const DualSenseDevice&) = delete;

    // Cerca e apre il primo DualSense connesso (priorita Bluetooth)
    bool connect();
    void disconnect();
    [[nodiscard]] bool is_connected() const noexcept;
    [[nodiscard]] bool is_bluetooth() const noexcept;

    // Legge il pacchetto corrente dal controller (timeout in millisecondi)
    bool poll(DualSenseState& out_state, int timeout_ms = 10);

    // Imposta il colore RGB della barra LED intorno al touchpad
    bool set_lightbar(uint8_t r, uint8_t g, uint8_t b);

private:
    bool enable_bluetooth_extended_mode();
    void parse_bluetooth_report(const uint8_t* buf, DualSenseState& out_state) const;

    hid_device* handle_ = nullptr;
    bool is_bluetooth_ = false;
    uint8_t bt_sequence_ = 0;
};

} // namespace ds::device