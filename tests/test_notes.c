/*
 * test_notes.c - minimal tests, no framework needed.
 * Run with: make test
 */
#include <stdio.h>
#include <math.h>
#include "mupitch.h"

static int failures = 0;

#define CHECK(cond) do { \
    if (!(cond)) { printf("FAIL %s:%d  %s\n", __FILE__, __LINE__, #cond); failures++; } \
} while (0)

int main(void)
{
    float cents;

    /* These fail until you implement src/notes.c - that's the idea. */
    CHECK(fabsf(mu_midi_to_freq(69) - 440.0f) < 0.01f);
    CHECK(mu_freq_to_midi(440.0f, &cents) == 69);
    CHECK(mu_note_octave(60) == 4);

    /* TODO: generate a 440 Hz sine wave, run mu_process, expect midi 69 */

    if (failures) printf("%d test(s) failed\n", failures);
    else          printf("all tests passed\n");
    return failures ? 1 : 0;
}
