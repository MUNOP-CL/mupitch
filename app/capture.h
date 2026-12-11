/*
 * capture.h - microphone input with ALSA (part of the app, not the library).
 */
#ifndef CAPTURE_H
#define CAPTURE_H

typedef struct capture capture;

/* device: e.g. "default" or "hw:0,0" */
capture *capture_open(const char *device, int sample_rate, int buffer_size);

/* Blocks until 'count' samples are read. Returns samples read, <0 on error */
int  capture_read(capture *c, float *samples, int count);

void capture_close(capture *c);

#endif /* CAPTURE_H */
