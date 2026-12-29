#include <iostream>
#include <cassert>
#include <cstdint>

int main() {

    // Test 1: Positive addition
    assert((10 + 20) == 30);

    // Test 2: Addition with zero
    assert((15 + 0) == 15);

    // Test 3: Negative number addition
    assert((-10 + 5) == -5);

    // Test 4: Maximum unsigned 8-bit addition
    uint8_t a = 100;
    uint8_t b = 50;

    assert((static_cast<unsigned>(a) +
            static_cast<unsigned>(b)) == 150);

    std::cout << "All addition tests passed!" << std::endl;

    return 0;
}
