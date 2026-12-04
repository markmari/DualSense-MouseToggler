#pragma once

#include <cstddef>
#include <cstdint>
#include <span>

namespace ds::device {

// Calcola il checksum CRC-32 standard (IEEE 802.3) anteponendo un byte seed (0xA2 per BT DualSense)
uint32_t compute_dualsense_bt_crc32(uint8_t seed, std::span<const uint8_t> data);

} // namespace ds::device