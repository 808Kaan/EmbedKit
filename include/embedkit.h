#ifndef EMBEDKIT_H
#define EMBEDKIT_H
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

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
