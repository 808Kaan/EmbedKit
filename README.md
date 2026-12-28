# EmbedKit

Small C99 building blocks for microcontroller applications. All state lives in caller-owned memory. Each update takes constant time and uses no heap, OS calls or board SDK.

| Module | API | Behavior |
| --- | --- | --- |
| Software timer | ek_timer_start, ek_timer_poll, ek_timer_stop | One-shot or periodic, rollover aware |
| Byte FIFO | ek_push, ek_pop | Rejects overflow, preserves unread bytes |
| Moving average | ek_mean | Averages available uint16_t samples, rounding down |
| Button debounce | ek_update | Reports both edges after a stable interval |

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

## Try it on your computer

From the repository root with GCC or Clang installed:

```sh
gcc -std=c99 -Wall -Wextra -Werror -pedantic -Iinclude src/embedkit.c tests/test.c -o check.exe
./check.exe
gcc -std=c99 -Iinclude src/embedkit.c examples/sensor.c -o sensor.exe
./sensor.exe
```

The [sensor demo](examples/sensor.c) queues four simulated readings and filters them with a three-sample window. The final result is (23 + 29 + 26) / 3 = 26.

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

Next: finite state machines. Developed with AI assistance.
