#include "device/dualsense_device.hpp"

#include "device/crc32.hpp"

#include <array>
#include <cstring>

namespace ds::device {

DualSenseDevice::DualSenseDevice() {
    hid_init();
}

DualSenseDevice::~DualSenseDevice() {
    disconnect();
    hid_exit();
}

bool DualSenseDevice::connect() {
    disconnect();

    hid_device_info* devs = hid_enumerate(kSonyVendorId, 0x0000);
    hid_device_info* current = devs;
    const char* target_path = nullptr;
    bool found_bt = false;

    while (current != nullptr) {
        const bool is_dualsense = (current->product_id == kDualSenseProductId ||
                                   current->product_id == kDualSenseEdgeProductId);
        if (is_dualsense) {
            const bool bt = (current->bus_type == HID_API_BUS_BLUETOOTH ||
                             current->interface_number == -1);
            if (bt) {
                target_path = current->path;
                found_bt = true;
                break;
            }
            if (target_path == nullptr) {
                target_path = current->path;
                found_bt = false;
            }
        }
        current = current->next;
    }

    if (target_path != nullptr) {
        handle_ = hid_open_path(target_path);
        is_bluetooth_ = found_bt;
    }

    hid_free_enumeration(devs);

    if (handle_ == nullptr) {
        return false;
    }

    if (is_bluetooth_ && !enable_bluetooth_extended_mode()) {
        disconnect();
        return false;
    }

    return true;
}

void DualSenseDevice::disconnect() {
    if (handle_ != nullptr) {
        hid_close(handle_);
        handle_ = nullptr;
    }
    is_bluetooth_ = false;
    bt_sequence_ = 0;
}

bool DualSenseDevice::is_connected() const noexcept {
    return handle_ != nullptr;
}

bool DualSenseDevice::is_bluetooth() const noexcept {
    return is_bluetooth_;
}

bool DualSenseDevice::enable_bluetooth_extended_mode() {
    // La lettura del Feature Report 0x05 sblocca i report completi 0x31 via Bluetooth
    std::array<uint8_t, 41> feature_buf{};
    feature_buf[0] = 0x05;
    const int res = hid_get_feature_report(handle_, feature_buf.data(), feature_buf.size());
    return res >= 0;
}

bool DualSenseDevice::poll(DualSenseState& out_state, int timeout_ms) {
    if (handle_ == nullptr) {
        return false;
    }

    std::array<uint8_t, 78> buffer{};
    const int bytes_read = hid_read_timeout(handle_, buffer.data(), buffer.size(), timeout_ms);

    if (bytes_read < 0) {
        disconnect();
        return false;
    }

    if (bytes_read == 0) {
        return false; // Nessun nuovo pacchetto entro il timeout
    }

    if (is_bluetooth_ && buffer[0] == 0x31 && bytes_read >= 12) {
        parse_bluetooth_report(buffer.data(), out_state);
        return true;
    }

    return false;
}

void DualSenseDevice::parse_bluetooth_report(const uint8_t* buf,
                                             DualSenseState& out_state) const {
    out_state.left_stick_x = buf[2];
    out_state.left_stick_y = buf[3];
    out_state.right_stick_x = buf[4];
    out_state.right_stick_y = buf[5];
    out_state.l2_trigger = buf[6];
    out_state.r2_trigger = buf[7];

    const uint8_t buttons_0 = buf[9];
    const uint8_t dpad_raw = buttons_0 & 0x0FU;
    out_state.dpad = (dpad_raw <= 7U) ? static_cast<DPadDirection>(dpad_raw)
                                      : DPadDirection::Neutral;
    out_state.square = (buttons_0 & 0x10U) != 0U;
    out_state.cross = (buttons_0 & 0x20U) != 0U;
    out_state.circle = (buttons_0 & 0x40U) != 0U;
    out_state.triangle = (buttons_0 & 0x80U) != 0U;

    const uint8_t buttons_1 = buf[10];
    out_state.l1 = (buttons_1 & 0x01U) != 0U;
    out_state.r1 = (buttons_1 & 0x02U) != 0U;
    out_state.l2_button = (buttons_1 & 0x04U) != 0U;
    out_state.r2_button = (buttons_1 & 0x08U) != 0U;
    out_state.create = (buttons_1 & 0x10U) != 0U;
    out_state.options = (buttons_1 & 0x20U) != 0U;
    out_state.l3 = (buttons_1 & 0x40U) != 0U;
    out_state.r3 = (buttons_1 & 0x80U) != 0U;

    const uint8_t buttons_2 = buf[11];
    out_state.ps = (buttons_2 & 0x01U) != 0U;
    out_state.touchpad_click = (buttons_2 & 0x02U) != 0U;
    out_state.mute = (buttons_2 & 0x04U) != 0U;
}

bool DualSenseDevice::set_lightbar(uint8_t r, uint8_t g, uint8_t b) {
    if (handle_ == nullptr || !is_bluetooth_) {
        return false;
    }

    std::array<uint8_t, 78> report{};
    report[0] = 0x31; // Report ID Bluetooth
    report[1] = static_cast<uint8_t>(bt_sequence_ << 4U);
    bt_sequence_ = static_cast<uint8_t>((bt_sequence_ + 1U) & 0x0FU);
    report[2] = 0x10; // Tag obbligatorio per i report Bluetooth DualSense

    report[3] = 0x00; // valid_flag0
    report[4] = 0x04; // valid_flag1: bit 2 (0x04) abilita controllo Lightbar RGB

    report[41] = 0x02; // valid_flag2: bit 1 (0x02) abilita lightbar_setup
    report[44] = 0x02; // lightbar_setup: 0x02 = accensione fissa
    report[45] = 0x00; // led_brightness: 0x00 = luminosita massima
    report[46] = 0x00; // player_leds
    report[47] = r;
    report[48] = g;
    report[49] = b;

    // Calcolo CRC-32 sui primi 74 byte (0..73) con seed 0xA2
    const uint32_t crc = compute_dualsense_bt_crc32(
        0xA2, std::span<const uint8_t>(report.data(), 74));

    report[74] = static_cast<uint8_t>(crc & 0xFFU);
    report[75] = static_cast<uint8_t>((crc >> 8U) & 0xFFU);
    report[76] = static_cast<uint8_t>((crc >> 16U) & 0xFFU);
    report[77] = static_cast<uint8_t>((crc >> 24U) & 0xFFU);

    const int written = hid_write(handle_, report.data(), report.size());
    return written >= 0;
}

} // namespace ds::device