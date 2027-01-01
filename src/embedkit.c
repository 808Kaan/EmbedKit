#include "embedkit.h"

bool ek_push(ek_ring *q, uint8_t byte)
{
    if (!q || !q->data || q->count >= q->capacity) return false;
    q->data[q->write] = byte;
    if (++q->write == q->capacity) q->write = 0;
    ++q->count;
    return true;
}

bool ek_pop(ek_ring *q, uint8_t *byte)
{
    if (!q || !q->data || !byte || !q->count) return false;
    *byte = q->data[q->read];
    if (++q->read == q->capacity) q->read = 0;
    --q->count;
    return true;
}

bool ek_mean(ek_filter *f, uint16_t sample, uint16_t *result)
{
    if (!f || !f->samples || !f->width || !result) return false;
    /* Remove first so the sum fits even with 65535 maximum samples. */
    if (f->count == f->width) f->sum -= f->samples[f->next];
    else ++f->count;
    f->samples[f->next] = sample;
    f->sum += sample;
    if (++f->next == f->width) f->next = 0;
    *result = (uint16_t)(f->sum / f->count);
    return true;
}

bool ek_update(ek_button *b, bool raw, uint32_t now_ms, uint32_t delay_ms)
{
    if (!b) return false;
    if (raw != b->candidate) {
        b->candidate = raw;
        b->since = now_ms;
    }
    /* Unsigned subtraction handles a counter rollover during debounce. */
    if (raw == b->stable || (uint32_t)(now_ms - b->since) < delay_ms)
        return false;
    b->stable = raw;
    return true;
}

bool ek_timer_start(ek_timer *timer, uint32_t now_ms, uint32_t interval_ms, bool periodic)
{
    if (!timer || !interval_ms) return false;
    *timer = (ek_timer){now_ms, interval_ms, periodic, true};
    return true;
}

uint32_t ek_timer_poll_count(ek_timer *timer, uint32_t now_ms)
{
    if (!timer || !timer->active || !timer->interval) return 0;
    uint32_t elapsed = now_ms - timer->start;
    if (elapsed < timer->interval) return 0;
    if (!timer->periodic) {
        timer->active = false;
        return 1;
    }
    uint32_t periods = elapsed / timer->interval;
    timer->start += periods * timer->interval;
    return periods;
}

bool ek_timer_poll(ek_timer *timer, uint32_t now_ms)
{
    return ek_timer_poll_count(timer, now_ms) != 0;
}

void ek_timer_stop(ek_timer *timer)
{
    if (timer) timer->active = false;
}

bool ek_next_state(uint8_t state, uint8_t event, const ek_transition *table,
                   size_t count, uint8_t *next)
{
    if (!next || !table) return false;
    for (size_t i = 0; i < count; ++i) {
        if (table[i].from == state && table[i].event == event) {
            *next = table[i].to;
            return true;
        }
    }
    return false;
}

bool ek_dispatch(uint8_t *state, uint8_t event,
                 const ek_transition *table, size_t count)
{
    return state && ek_next_state(*state, event, table, count, state);
}

bool ek_timer_remaining(const ek_timer *timer, uint32_t now_ms, uint32_t *remaining_ms)
{
    if (!timer || !timer->active || !timer->interval || !remaining_ms) return false;
    const uint32_t elapsed = now_ms - timer->start;
    *remaining_ms = elapsed >= timer->interval ? 0 : timer->interval - elapsed;
    return true;
}
