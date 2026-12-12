#include "device/crc32.hpp"

#include <array>
#include <iostream>
#include <span>

using namespace std;

/**
 * Confronta il risultato con il valore atteso e segnala eventuali differenze.
 */
bool check_crc32(const char* name, uint8_t seed, span<const uint8_t> data, uint32_t expected) {
    const uint32_t actual = ds::device::compute_dualsense_bt_crc32(seed, data);
    if (actual == expected) {
        return true;
    }

    cerr << name << ": expected 0x" << hex << expected
         << ", got 0x" << actual << '\n';
    return false;
}

int main() {
    constexpr array<uint8_t, 9> known_data{
        '1', '2', '3', '4', '5', '6', '7', '8', '9'
    };

    bool passed = true;
    passed &= check_crc32("empty data, seed 0xA2", 0xA2, {}, 0xEADA2D49U);
    passed &= check_crc32("empty data, seed 0x00", 0x00, {}, 0xD202EF8DU);
    passed &= check_crc32("known data, seed 0xA2", 0xA2, known_data, 0x63DA9F12U);
    passed &= check_crc32("known data, seed 0x00", 0x00, known_data, 0xCE7745FEU);
    passed &= check_crc32("known data, seed 0xFF", 0xFF, known_data, 0x2F3092EAU);

    return passed ? 0 : 1;
}
