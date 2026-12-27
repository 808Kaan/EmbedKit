#include "embedkit.h"
#include <stdio.h>

int main(void)
{
    uint8_t bytes[4];
    uint16_t history[3];
    ek_ring rx = {.data = bytes, .capacity = sizeof bytes};
    ek_filter filter = {.samples = history, .width = 3};
    const uint8_t readings[] = {20, 23, 29, 26};

    for (size_t i = 0; i < sizeof readings; ++i)
        if (!ek_push(&rx, readings[i])) return 1;

    uint8_t raw;
    uint16_t mean;
    while (ek_pop(&rx, &raw)) {
        if (!ek_mean(&filter, raw, &mean)) return 1;
        printf("raw=%u mean=%u\n", (unsigned)raw, (unsigned)mean);
    }
    return 0;
}
