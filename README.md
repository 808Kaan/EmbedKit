![EmbedKit - portable C99 for microcontrollers](docs/embedkit.svg)

[![Host tests](https://github.com/808Kaan/EmbedKit/actions/workflows/host.yml/badge.svg?branch=main)](https://github.com/808Kaan/EmbedKit/actions/workflows/host.yml)
![C99](https://img.shields.io/badge/C-99-235771)
![Allocation](https://img.shields.io/badge/heap-none-137660)

# EmbedKit

Queue bytes, smooth noisy readings, debounce switches and schedule periodic work in a microcontroller loop. The state machine scans a transition table. Other updates take constant time. You supply the storage and the clock.

[Run the demo](#try-it-on-your-computer) · [Read the API](include/embedkit.h) · [Inspect the tests](tests/test.c)

## How the modules fit together

```mermaid
flowchart LR
    clock[Millisecond clock] --> timer[Software timer]
    timer -->|sample due| read[Read sensor]
    read --> fifo[Byte FIFO]
    fifo --> mean[Moving average]
    mean --> app[Application]
    gpio[GPIO level] --> key[Debounce]
    clock --> key
    key -->|stable edge| app
```

This is one possible firmware design. Each module works independently. The demo below uses only the FIFO and filter.

| Module | API | Behavior |
| --- | --- | --- |
| State machine | ek_next_state, ek_dispatch | First matching state and event wins |
| Software timer | ek_timer_start, ek_timer_poll, ek_timer_poll_count, ek_timer_remaining, ek_timer_stop | One-shot or periodic, rollover aware |
| Byte FIFO | ek_push, ek_pop | Rejects overflow, preserves unread bytes |
| Moving average | ek_mean | Averages available uint16_t samples, rounding down |
| Button debounce | ek_update | Reports both edges after a stable interval |

## Try it on your computer

Clone the repository and run these commands from its root with GCC or Clang installed. No board is needed.

```sh
gcc -std=c99 -Wall -Wextra -Werror -pedantic -Iinclude src/embedkit.c tests/test.c -o check.exe
./check.exe
gcc -std=c99 -Iinclude src/embedkit.c examples/sensor.c -o sensor.exe
./sensor.exe
```

The [sensor demo](examples/sensor.c) queues four simulated readings and smooths them with a three-sample window.

```text
raw=20 mean=20
raw=23 mean=21
raw=29 mean=24
raw=26 mean=26
```

The filter rounds down while the window fills. At the fourth reading, 20 drops out and the mean becomes (23 + 29 + 26) / 3 = 26.

```c
#include "embedkit.h"

static uint16_t history[3];
static ek_filter filter = {.samples = history, .width = 3};

bool smooth_reading(uint16_t raw, uint16_t *result)
{
    return ek_mean(&filter, raw, result);
}
```

## Handle a sensor fault

The [state machine example](examples/machine.c) accepts a start event while idle. After a sensor error it ignores further starts until a reset.

```sh
gcc -std=c99 -Wall -Wextra -Werror -pedantic -Iinclude src/embedkit.c examples/machine.c -o machine.exe
./machine.exe
```

```text
preview idle -> sampling
handled sampling
handled fault
ignored fault
handled idle
```

Use `ek_next_state(state, START, rules, count, &next)` to preview a command before applying it. Pass a separate output variable so the current state stays unchanged. A rejected event leaves the output untouched. A self-loop is valid even when the destination equals the current state.

Pass a pointer to your current uint8_t state, an event, a table and its entry count to ek_dispatch. The first matching row handles the event, including self-loops. A missing match, empty table or null argument returns false without modifying the state. Each call scans at most the supplied row count and uses constant extra space.

## Sample a sensor without blocking

```c
#include "embedkit.h"

static ek_timer sample;

void setup_sampling(uint32_t now_ms)
{
    ek_timer_start(&sample, now_ms, 100, true);
}

bool sample_due(uint32_t now_ms)
{
    return ek_timer_poll(&sample, now_ms);
}
```

Start at 0 ms and poll in your main loop. A late poll at 350 ms returns true once. The next deadline stays at 400 ms. Pass false for a one-shot or call ek_timer_stop to cancel. Zero intervals are rejected. Use a monotonic 32-bit millisecond clock and poll before elapsed time since the last scheduled tick reaches a full clock cycle.

### Count missed deadlines

Use `ek_timer_poll_count` instead of `ek_timer_poll` when you need to track overruns. Both consume the same deadlines. A periodic timer returns the number of elapsed periods in constant time. A one-shot returns 1 just once. An idle timer returns 0.

The [timer example](examples/timer.c) assumes one measurement per successful poll. At 350 ms, three deadlines have passed but only one measurement can be taken. The next deadline stays at 400 ms.

```sh
gcc -std=c99 -Wall -Wextra -Werror -pedantic -Iinclude src/embedkit.c examples/timer.c -o timer.exe
./timer.exe
```

```text
350 ms: 3 due, 2 skipped, 50 ms left
399 ms: 0 due, 0 skipped, 1 ms left
400 ms: 1 due, 0 skipped, 100 ms left
```

### Inspect the next deadline

Call `ek_timer_remaining(&timer, now_ms, &wait_ms)` to plan the next wake-up without consuming any events. For an active timer it returns true and writes the delay in milliseconds. Zero means a deadline is due. A stopped timer, a consumed one-shot or a null pointer returns false and leaves the output unchanged.

In the example above, querying at 350 ms **before** polling yields 0 ms. Polling still reports three elapsed periods. Querying again **after** polling yields 50 ms until the 400 ms deadline.

## Use in firmware

Compile [src/embedkit.c](src/embedkit.c) and add [include](include) to your include path. An ESP-IDF project can also place this folder under components/embedkit using the included component file.

```c
#include "embedkit.h"

static ek_button key = {0};

bool pressed(bool raw_level, uint32_t now_ms)
{
    return ek_update(&key, raw_level, now_ms, 20) && key.stable;
}
```

Poll regularly with an active-high input and a millisecond counter. A change must persist across samples for 20 ms in this example. Unsigned subtraction handles a wrap during the interval. Keep observation gaps well below a full counter cycle.

Zero-initialize each instance, then provide valid storage and a nonzero capacity or width. Keep storage alive and configuration fixed while in use. Serialize access if sharing state between tasks or interrupts.

## Validation

Host tests cover FIFO wraparound and overflow, filter warm-up and eviction, switch bounce and timer rollover. Run tests with assertions enabled. ESP-IDF integration and physical ESP32 behavior still need hardware validation.

Developed with AI assistance.
