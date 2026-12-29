#ifndef BIT_UTILS_H
#define BIT_UTILS_H

#include <cstdint>
#include <cassert>

// Extract bits from position 'high' down to 'low'
inline uint32_t extract_bits(uint32_t value,
                             unsigned high,
                             unsigned low) {

    assert(high < 32);
    assert(low <= high);

    unsigned width = high - low + 1;

    uint32_t mask;

    if (width == 32) {
        mask = UINT32_MAX;
    } else {
        mask = (1u << width) - 1u;
    }

    return (value >> low) & mask;
}

#endif
