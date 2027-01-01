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
    const size_t count = sizeof rules / sizeof rules[0];
    uint8_t next;
    if (!ek_next_state(state, START, rules, count, &next)) return 1;
    printf("preview %s -> %s\n", names[state], names[next]);
    for (size_t i = 0; i < sizeof events; ++i) {
        bool ok = ek_dispatch(&state, events[i], rules, count);
        printf("%s %s\n", ok ? "handled" : "ignored", names[state]);
    }
    return state == IDLE ? 0 : 1;
}
