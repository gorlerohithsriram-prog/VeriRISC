#ifndef BIT_UTILS_H
#define BIT_UTILS_H

#include <cstdint>

// Extract bits from position 'high' down to 'low'
inline uint32_t extract_bits(uint32_t value, unsigned high, unsigned low) {

    uint32_t mask = (1u << (high - low + 1)) - 1u;

    return (value >> low) & mask;
}

#endif
