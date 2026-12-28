#include "embedkit.h"
#include <stdio.h>

enum { IDLE, SAMPLING, FAULT };
enum { START, STOP, ERROR_EVENT, RESET };

int main(void)
{
    static const ek_transition rules[] = {
        {IDLE, START, SAMPLING},
        {SAMPLING, STOP, IDLE},
        {SAMPLING, ERROR_EVENT, FAULT},
        {FAULT, RESET, IDLE}
    };
    const uint8_t events[] = {START, ERROR_EVENT, START, RESET};
    const char *names[] = {"idle", "sampling", "fault"};
    uint8_t state = IDLE;
    for (size_t i = 0; i < sizeof events; ++i) {
        bool ok = ek_dispatch(&state, events[i], rules, sizeof rules / sizeof rules[0]);
        printf("%s %s\n", ok ? "handled" : "ignored", names[state]);
    }
    return state == IDLE ? 0 : 1;
}
