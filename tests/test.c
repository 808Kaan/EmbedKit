#include "embedkit.h"
#include <assert.h>
#include <stdio.h>

static void fifo(void)
{
    uint8_t data[3], out = 99;
    ek_ring q = {.data = data, .capacity = 3};
    assert(!ek_pop(&q, &out) && out == 99);
    assert(ek_push(&q, 1) && ek_push(&q, 2) && ek_push(&q, 3));
    assert(!ek_push(&q, 4) && !ek_pop(&q, NULL));
    assert(ek_pop(&q, &out) && out == 1);
    assert(ek_push(&q, 4));
    for (int i = 2; i <= 4; ++i)
        assert(ek_pop(&q, &out) && out == i);
    assert(!q.count);
    assert(!ek_push(&(ek_ring){.data = data}, 1));
}

static void average(void)
{
    uint16_t buf[3], out;
    ek_filter f = {.samples = buf, .width = 3};
    assert(ek_mean(&f, 10, &out) && out == 10);
    assert(ek_mean(&f, 11, &out) && out == 10);
    assert(ek_mean(&f, 15, &out) && out == 12);
    assert(ek_mean(&f, 22, &out) && out == 16);
    assert(!ek_mean(&(ek_filter){.samples = buf}, 0, &out));
    for (int i = 0; i < 4; ++i) assert(ek_mean(&f, UINT16_MAX, &out));
    assert(out == UINT16_MAX);
}

static void debounce(void)
{
    ek_button b = {0};
    assert(!ek_update(&b, true, 1, 5));
    assert(!ek_update(&b, false, 3, 5));
    assert(!ek_update(&b, true, 4, 5));
    assert(!ek_update(&b, true, 8, 5));
    assert(ek_update(&b, true, 9, 5) && b.stable);
    assert(!ek_update(&b, true, 10, 5));
    assert(!ek_update(&b, false, UINT32_MAX - 2, 5));
    assert(!ek_update(&b, false, 1, 5));
    assert(ek_update(&b, false, 2, 5) && !b.stable);
    assert(ek_update(&b, true, 3, 0));
}

static void timers(void)
{
    ek_timer t = {0};
    assert(!ek_timer_poll(&t, 0));
    assert(!ek_timer_start(&t, 0, 0, true));
    assert(ek_timer_start(&t, UINT32_MAX - 2, 5, false));
    assert(!ek_timer_poll(&t, 1));
    assert(ek_timer_poll(&t, 2));
    assert(!ek_timer_poll(&t, 9));
    assert(ek_timer_start(&t, 10, 10, true));
    assert(ek_timer_poll(&t, 47));
    assert(!ek_timer_poll(&t, 47));
    assert(!ek_timer_poll(&t, 49));
    assert(ek_timer_poll(&t, 50));
    ek_timer_stop(&t);
    assert(!ek_timer_poll(&t, 100));
    assert(ek_timer_start(&t, UINT32_MAX - 4, 10, true));
    assert(ek_timer_poll(&t, 7));
    assert(ek_timer_poll(&t, 15));
}

static void transitions(void)
{
    const ek_transition rules[] = {{0, 1, 2}, {0, 1, 3}, {2, 1, 2}, {2, 255, 0}};
    uint8_t state = 0;
    assert(!ek_dispatch(NULL, 1, rules, 4));
    assert(!ek_dispatch(&state, 1, NULL, 4));
    assert(!ek_dispatch(&state, 1, rules, 0) && state == 0);
    assert(ek_dispatch(&state, 1, rules, 4) && state == 2);
    assert(!ek_dispatch(&state, 7, rules, 4) && state == 2);
    assert(ek_dispatch(&state, 1, rules, 4) && state == 2);
    assert(ek_dispatch(&state, 255, rules, 4) && state == 0);
}

static void period_counts(void)
{
    ek_timer t = {0};
    assert(ek_timer_poll_count(NULL, 10) == 0);
    assert(ek_timer_poll_count(&t, 10) == 0);
    assert(ek_timer_start(&t, 0, 100, true));
    assert(ek_timer_poll_count(&t, 350) == 3);
    assert(!ek_timer_poll(&t, 399));
    assert(ek_timer_poll(&t, 400));
    assert(ek_timer_poll_count(&t, 400) == 0);
    assert(ek_timer_start(&t, UINT32_MAX - 9, 10, true));
    assert(ek_timer_poll_count(&t, 25) == 3);
    assert(ek_timer_poll_count(&t, 30) == 1);
    assert(ek_timer_start(&t, 0, 1, false));
    assert(ek_timer_poll_count(&t, 99) == 1);
    assert(ek_timer_poll_count(&t, 100) == 0);
    assert(ek_timer_start(&t, 0, 1, true));
    assert(ek_timer_poll_count(&t, UINT32_MAX) == UINT32_MAX);
    assert(ek_timer_poll_count(&t, 0) == 1);
}

static void remaining_time(void)
{
    ek_timer t = {0};
    uint32_t ms = 42;
    assert(!ek_timer_remaining(NULL, 0, &ms));
    assert(!ek_timer_remaining(&t, 0, &ms) && ms == 42);
    assert(ek_timer_start(&t, 0, 100, true));
    assert(!ek_timer_remaining(&t, 0, NULL));
    assert(ek_timer_remaining(&t, 350, &ms) && ms == 0);
    assert(ek_timer_poll_count(&t, 350) == 3);
    assert(ek_timer_remaining(&t, 350, &ms) && ms == 50);
    ek_timer_stop(&t);
    assert(!ek_timer_remaining(&t, 351, &ms) && ms == 50);
    assert(ek_timer_start(&t, UINT32_MAX - 4, 10, false));
    assert(ek_timer_remaining(&t, 4, &ms) && ms == 1);
    assert(ek_timer_remaining(&t, 5, &ms) && ms == 0);
    assert(ek_timer_poll(&t, 5));
    assert(!ek_timer_remaining(&t, 5, &ms));
    assert(ek_timer_start(&t, 1, UINT32_MAX, true));
    assert(ek_timer_remaining(&t, 1, &ms) && ms == UINT32_MAX);
}

static void preview(void)
{
    const ek_transition rules[] = {{0, 1, 2}, {0, 1, 3}, {2, 1, 2}, {2, 255, 0}};
    uint8_t next = 77;
    assert(!ek_next_state(0, 1, NULL, 4, &next));
    assert(!ek_next_state(0, 1, rules, 0, &next));
    assert(!ek_next_state(0, 1, rules, 4, NULL));
    assert(!ek_next_state(0, 2, rules, 4, &next) && next == 77);
    assert(ek_next_state(0, 1, rules, 4, &next) && next == 2);
    assert(ek_next_state(2, 1, rules, 4, &next) && next == 2);
    assert(ek_next_state(2, 255, rules, 4, &next) && next == 0);
}

int main(void)
{
    preview();
    transitions();
    remaining_time();
    period_counts();
    timers();
    fifo();
    average();
    debounce();
    puts("State machine, timers, FIFO, moving average and debounce passed");
    return 0;
}
