#ifndef EMBEDKIT_H
#define EMBEDKIT_H
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* First matching transition wins. A self-loop also counts as handled. */
typedef struct {
    uint8_t from, event, to;
} ek_transition;

/* Preview the first matching destination. On failure, next is unchanged. */
bool ek_next_state(uint8_t state, uint8_t event, const ek_transition *table,
                   size_t count, uint8_t *next);

bool ek_dispatch(uint8_t *state, uint8_t event,
                 const ek_transition *table, size_t count);

/* One-shot or periodic timer. Poll at least once per uint32_t clock cycle.
 * A delayed poll coalesces missed periods into one event without phase drift. */
typedef struct {
    uint32_t start, interval;
    bool periodic, active;
} ek_timer;

bool ek_timer_start(ek_timer *timer, uint32_t now_ms, uint32_t interval_ms, bool periodic);
/* Consume due periods. One-shots return at most one. Shares state with poll. */
uint32_t ek_timer_poll_count(ek_timer *timer, uint32_t now_ms);
bool ek_timer_poll(ek_timer *timer, uint32_t now_ms);
/* Read without consuming a deadline. False leaves the output unchanged. */
bool ek_timer_remaining(const ek_timer *timer, uint32_t now_ms, uint32_t *remaining_ms);
void ek_timer_stop(ek_timer *timer);

/* Zero-initialize before use. Storage must remain valid throughout use. */
typedef struct {
    uint8_t *data;
    size_t capacity, read, write, count;
} ek_ring;

bool ek_push(ek_ring *q, uint8_t byte);
bool ek_pop(ek_ring *q, uint8_t *byte);

typedef struct {
    uint16_t *samples;
    uint16_t width, next, count;
    uint32_t sum;
} ek_filter;

/* Mean of available samples, rounded down. */
bool ek_mean(ek_filter *f, uint16_t sample, uint16_t *result);

typedef struct {
    bool stable, candidate;
    uint32_t since;
} ek_button;

/* Returns true only on a confirmed change. Read b->stable for the new level. */
bool ek_update(ek_button *b, bool raw, uint32_t now_ms, uint32_t delay_ms);

#ifdef __cplusplus
}
#endif
#endif
