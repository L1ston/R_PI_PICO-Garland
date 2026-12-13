#include "pico/stdlib.h"

#include <stddef.h>
#include <stdint.h>

// Active-low button to GND. The pin's pull-up holds it high when released.
#define BUTTON_PIN 19

// A new level must hold this long before it counts. Releases re-arm the button.
#define DEBOUNCE_US 50000

// How long each animation frame stays on the garland.
#define FRAME_PERIOD_US 500000

// Button and frame timers are checked on this cadence. Short enough that a
// press feels immediate, long enough that the core is not spinning.
#define POLL_MS 5

// A frame is one byte, so the garland can have at most eight channels.
#define MAX_CHANNELS 8

// Physical order along the garland, not GPIO number order.
// Bit 0 of a frame drives the first pin. Delete a pin that is not wired,
// or the chase effect will spend a frame on a channel with nothing attached.
static const uint channel_pins[] = {
    15,
    8,
    4,
    16,
    20,
    0,
};

#define CHANNEL_COUNT (sizeof(channel_pins) / sizeof(channel_pins[0]))

_Static_assert(CHANNEL_COUNT >= 1 && CHANNEL_COUNT <= MAX_CHANNELS,
               "channel count must fit in one frame byte");

typedef struct {
    const uint8_t *frames;
    uint8_t frame_count;
} effect_t;

static uint8_t alternate_frames[2];
static uint8_t chase_frames[CHANNEL_COUNT];
static uint8_t blink_frames[2];

// Button order: Alternate, Chase, Blink.
static effect_t effects[] = {
    {alternate_frames, 2},
    {chase_frames, (uint8_t)CHANNEL_COUNT},
    {blink_frames, 2},
};

#define EFFECT_COUNT (sizeof(effects) / sizeof(effects[0]))

static void build_effects(void)
{
    uint8_t even_channels = 0;
    uint8_t odd_channels = 0;
    uint8_t all_channels = 0;

    for (size_t channel = 0; channel < CHANNEL_COUNT; channel++) {
        uint8_t bit = (uint8_t)(1u << channel);
        all_channels |= bit;
        if ((channel % 2u) == 0u) {
            even_channels |= bit;
        } else {
            odd_channels |= bit;
        }
        chase_frames[channel] = bit;
    }

    alternate_frames[0] = even_channels;
    alternate_frames[1] = odd_channels;
    blink_frames[0] = all_channels;
    blink_frames[1] = 0;
}

static void show_frame(const effect_t *effect, uint8_t step)
{
    uint8_t frame = effect->frames[step];

    for (size_t channel = 0; channel < CHANNEL_COUNT; channel++) {
        gpio_put(channel_pins[channel], (frame >> channel) & 1u);
    }
}

// Returns true once per press. The timer keeps running while the level settles,
// so debounce does not freeze the animation.
static bool button_pressed(absolute_time_t now)
{
    static bool stable_high = true;
    static bool change_pending = false;
    static absolute_time_t change_started;

    bool high = gpio_get(BUTTON_PIN);

    if (high == stable_high) {
        change_pending = false;
        return false;
    }

    if (!change_pending) {
        change_pending = true;
        change_started = now;
        return false;
    }

    if (absolute_time_diff_us(change_started, now) < DEBOUNCE_US) {
        return false;
    }

    stable_high = high;
    change_pending = false;
    return !stable_high;
}

int main(void)
{
    gpio_init(BUTTON_PIN);
    gpio_set_dir(BUTTON_PIN, GPIO_IN);
    gpio_pull_up(BUTTON_PIN);

    for (size_t channel = 0; channel < CHANNEL_COUNT; channel++) {
        gpio_init(channel_pins[channel]);
        gpio_set_dir(channel_pins[channel], GPIO_OUT);
        gpio_put(channel_pins[channel], 0);
    }

    build_effects();

    size_t mode = 0;
    uint8_t step = 0;
    absolute_time_t last_frame = get_absolute_time();
    show_frame(&effects[mode], step);

    while (true) {
        absolute_time_t now = get_absolute_time();

        if (button_pressed(now)) {
            mode = (mode + 1u) % EFFECT_COUNT;
            step = 0;
            last_frame = now;
            show_frame(&effects[mode], step);
        } else if (absolute_time_diff_us(last_frame, now) >= FRAME_PERIOD_US) {
            last_frame = now;
            step = (uint8_t)((step + 1u) % effects[mode].frame_count);
            show_frame(&effects[mode], step);
        }

        sleep_ms(POLL_MS);
    }
}
