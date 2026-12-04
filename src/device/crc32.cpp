#include "device/crc32.hpp"

#include <array>

namespace ds::device {

namespace {

constexpr std::array<uint32_t, 256> generate_crc32_table() {
    std::array<uint32_t, 256> table{};
    for (uint32_t i = 0; i < 256; ++i) {
        uint32_t crc = i;
        for (int bit = 0; bit < 8; ++bit) {
            if ((crc & 1U) != 0U) {
                crc = (crc >> 1U) ^ 0xEDB88320U;
            } else {
                crc >>= 1U;
            }
        }
        table[i] = crc;
    }
    return table;
}

constexpr auto kCrc32Table = generate_crc32_table();

} // namespace

uint32_t compute_dualsense_bt_crc32(uint8_t seed, std::span<const uint8_t> data) {
    uint32_t crc = 0xFFFFFFFFU;
    crc = kCrc32Table[(crc ^ seed) & 0xFFU] ^ (crc >> 8U);

    for (uint8_t byte : data) {
        crc = kCrc32Table[(crc ^ byte) & 0xFFU] ^ (crc >> 8U);
    }

    return crc ^ 0xFFFFFFFFU;
}

} // namespace ds::device