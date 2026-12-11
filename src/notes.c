/*
 * notes.c - conversions between frequency, MIDI number and note names.
 */
#include "mupitch.h"

float mu_midi_to_freq(int midi)
{
    /* TODO: 440 * 2^((midi - 69) / 12) */
    (void)midi;
    return 0.0f;
}

int mu_freq_to_midi(float freq, float *cents)
{
    /* TODO: n = 69 + 12 * log2(freq / 440), round, fill *cents */
    (void)freq;
    if (cents) *cents = 0.0f;
    return -1;
}

const char *mu_note_name(int midi)
{
    /* TODO: table of 12 names, index midi % 12 */
    (void)midi;
    return "?";
}

int mu_note_octave(int midi)
{
    /* TODO: midi / 12 - 1 */
    (void)midi;
    return 0;
}

int mu_compare(int expected_midi, const mu_note *played)
{
    /* TODO: return played->midi - expected_midi (handle silence) */
    (void)expected_midi;
    (void)played;
    return 0;
}
