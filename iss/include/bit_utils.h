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

// Insert a field into a specific bit range
inline uint32_t insert_bits(uint32_t original,
                            uint32_t field,
                            unsigned high,
                            unsigned low) {

    assert(high < 32);
    assert(low <= high);

    unsigned width = high - low + 1;

    uint32_t mask = (width == 32)
                    ? UINT32_MAX
                    : ((1u << width) - 1u);

    assert((field & ~mask) == 0);

    original &= ~(mask << low);

    original |= (field << low);

    return original;
}

// Sign-extend a value from 'bits' width to 32 bits
inline int32_t sign_extend(uint32_t value, unsigned bits) {

    assert(bits >= 1 && bits <= 32);

    uint32_t sign_bit = 1u << (bits - 1);

    uint32_t mask = (bits == 32)
                    ? UINT32_MAX
                    : ((1u << bits) - 1u);

    value &= mask;

    if (value & sign_bit) {
        return static_cast<int32_t>(
            static_cast<int64_t>(value) - (int64_t{1} << bits)
        );
    }

    return static_cast<int32_t>(value);
}

#endif
