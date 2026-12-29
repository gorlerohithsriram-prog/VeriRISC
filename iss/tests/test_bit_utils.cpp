#include <iostream>
#include <cassert>
#include "bit_utils.h"

int main() {

    // Test 1: Extract opcode (bits 6:0)
    uint32_t instruction = 0x009607B3;
    assert(extract_bits(instruction, 6, 0) == 0x33);

    // Test 2: Extract destination register (bits 11:7)
    assert(extract_bits(instruction, 11, 7) == 15);

    // Test 3: Extract all 32 bits
    assert(extract_bits(instruction, 31, 0) == instruction);

    // Test 4: Insert a field into bits 11:7
    uint32_t result = insert_bits(0x00000033, 5, 11, 7);
    assert(result == 0x000002B3);

    // Test 5: Sign extend a positive 12-bit value
    assert(sign_extend(0x064, 12) == 100);

    // Test 6: Sign extend a negative 12-bit value
    assert(sign_extend(0xEEF, 12) == -273);

    // Test 7: Sign extend a 32-bit value
    assert(sign_extend(0xFFFFFFFF, 32) == -1);

    std::cout << "All bit utility tests passed!" << std::endl;

    return 0;
}
