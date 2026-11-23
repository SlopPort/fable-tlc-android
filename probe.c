#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <time.h>

enum { sample_count = 4096, pass_count = 2000 };

static uint32_t transform(uint32_t value)
{
    value ^= value << 13;
    value ^= value >> 17;
    return value ^ (value << 5);
}

int main(void)
{
    uint32_t samples[sample_count];
    for (uint32_t i = 0; i < sample_count; ++i) {
        samples[i] = i + 1;
    }

    const clock_t start = clock();
    for (int pass = 0; pass < pass_count; ++pass) {
        for (int i = 0; i < sample_count; ++i) {
            samples[i] = transform(samples[i]);
        }
    }
    const clock_t end = clock();

    uint32_t checksum = UINT32_C(2166136261);
    for (int i = 0; i < sample_count; ++i) {
        checksum = (checksum ^ samples[i]) * UINT32_C(16777619);
    }
    printf("checksum=%08" PRIx32 "\n", checksum);
    if (start != (clock_t)-1 && end != (clock_t)-1) {
        printf("cpu_seconds=%.6f\n", ((double)end - start) / CLOCKS_PER_SEC);
    }
    return 0;
}
