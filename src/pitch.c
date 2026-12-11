/*
 * pitch.c - pitch detection (autocorrelation first, YIN later).
 */
#include <stdlib.h>
#include "mupitch.h"

/* Private definition of the opaque type: only this file knows the fields */
struct mu_detector {
    int    sample_rate;
    int    buffer_size;
    float *work;          /* scratch buffer for the algorithm */
};

mu_detector *mu_create(int sample_rate, int buffer_size)
{
    mu_detector *d = malloc(sizeof *d);
    if (!d) return NULL;

    d->sample_rate = sample_rate;
    d->buffer_size = buffer_size;
    d->work = calloc((size_t)buffer_size, sizeof *d->work);
    if (!d->work) { free(d); return NULL; }

    return d;
}

void mu_destroy(mu_detector *d)
{
    if (!d) return;
    free(d->work);
    free(d);
}

int mu_process(mu_detector *d, const float *samples, int count, mu_note *out)
{
    if (!d || !samples || !out) return -1;

    /* TODO:
     *  1. RMS of the buffer -> if too quiet, out->midi = -1 and return
     *  2. autocorrelation -> find the lag with the strongest repetition
     *  3. freq = sample_rate / lag
     *  4. out->midi = mu_freq_to_midi(freq, &out->cents)
     */
    (void)count;
    out->midi = -1;
    out->freq = 0.0f;
    out->cents = 0.0f;
    out->confidence = 0.0f;
    return 0;
}
