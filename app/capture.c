/*
 * capture.c - ALSA implementation.
 *
 * Step 2 of the project: replace the stubs with
 *   snd_pcm_open(), snd_pcm_set_params(), snd_pcm_readi(), snd_pcm_close()
 * and add  -lasound  to LDLIBS in the Makefile.
 */
#include <stdlib.h>
#include "capture.h"

struct capture {
    int sample_rate;
    int buffer_size;
    /* TODO: snd_pcm_t *pcm; */
};

capture *capture_open(const char *device, int sample_rate, int buffer_size)
{
    (void)device;
    capture *c = malloc(sizeof *c);
    if (!c) return NULL;
    c->sample_rate = sample_rate;
    c->buffer_size = buffer_size;
    /* TODO: open the ALSA device */
    return c;
}

int capture_read(capture *c, float *samples, int count)
{
    /* TODO: snd_pcm_readi() into samples */
    (void)c;
    for (int i = 0; i < count; i++) samples[i] = 0.0f;
    return count;
}

void capture_close(capture *c)
{
    /* TODO: snd_pcm_close() */
    free(c);
}
