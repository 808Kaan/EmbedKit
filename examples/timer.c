#include "embedkit.h"
#include <inttypes.h>
#include <stdio.h>

int main(void)
{
    ek_timer t;
    if (!ek_timer_start(&t, 0, 100, true)) return 1;
    const uint32_t polls[] = {350, 399, 400};
    for (size_t i = 0; i < sizeof polls / sizeof polls[0]; ++i) {
        uint32_t due = ek_timer_poll_count(&t, polls[i]);
        printf("%" PRIu32 " ms: %" PRIu32 " due, %" PRIu32 " skipped\n",
               polls[i], due, due ? due - 1 : 0);
    }
    return 0;
}
