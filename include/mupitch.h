/*
 * mupitch.h - public API
 *
 * The library only analyzes samples. It does NOT open the microphone;
 * the application gives it buffers of float samples (-1.0 .. 1.0).
 */
#ifndef MUPITCH_H
#define MUPITCH_H

#ifdef __cplusplus
extern "C" {
#endif

/* Opaque type: users only see a pointer, internals live in src/ */
typedef struct mu_detector mu_detector;

typedef struct {
    int   midi;        /* detected MIDI note (69 = A4), -1 if silence/unknown */
    float freq;        /* fundamental frequency in Hz                         */
    float cents;       /* deviation from the nearest note (-50 .. +50)        */
    float confidence;  /* 0.0 .. 1.0                                          */
} mu_note;

/* --- detector lifetime ------------------------------------------------ */
mu_detector *mu_create(int sample_rate, int buffer_size);
void         mu_destroy(mu_detector *d);

/* --- analysis --------------------------------------------------------- */
/* Returns 0 on success, negative on error. Result is written to *out.     */
int mu_process(mu_detector *d, const float *samples, int count, mu_note *out);

/* --- note helpers (src/notes.c) --------------------------------------- */
float       mu_midi_to_freq(int midi);
int         mu_freq_to_midi(float freq, float *cents);
const char *mu_note_name(int midi);          /* 64 -> "E"   */
int         mu_note_octave(int midi);        /* 64 -> 4     */

/* 0 = correct note, otherwise the difference in semitones (played - expected) */
int mu_compare(int expected_midi, const mu_note *played);

#ifdef __cplusplus
}
#endif

#endif /* MUPITCH_H */
