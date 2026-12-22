#include <cstdio>
#include <cstdint>
int main() {
    const uint32_t input = 0x12345678u;
    const uint32_t result = (input << 5) | (input >> 27);
    std::printf("slopport-cpp-smoke %08x\n", result);
    return result == 0x468acf02u ? 0 : 1;
}
