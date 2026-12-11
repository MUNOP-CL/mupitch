/*
 * main.c - terminal app: listen, detect, compare with the expected notes.
 */
#include <stdio.h>
#include "mupitch.h"
#include "capture.h"

#define SAMPLE_RATE 48000
#define BUFFER_SIZE 4096

int main(void)
{
    /* Melody to play (MIDI numbers). Later: load from a file. */
    const int melody[] = { 64, 65, 67, 69 };   /* E4 F4 G4 A4 */
    const int n_notes  = sizeof melody / sizeof melody[0];

    float buffer[BUFFER_SIZE];
    mu_note played;

    capture *mic = capture_open("default", SAMPLE_RATE, BUFFER_SIZE);
    mu_detector *det = mu_create(SAMPLE_RATE, BUFFER_SIZE);
    if (!mic || !det) {
        fprintf(stderr, "init failed\n");
        return 1;
    }

    /* TODO: loop over the melody, wait for a stable note, compare */
    for (int i = 0; i < n_notes; i++) {
        capture_read(mic, buffer, BUFFER_SIZE);
        mu_process(det, buffer, BUFFER_SIZE, &played);
        printf("expected %d, played %d, diff %d\n",
               melody[i], played.midi, mu_compare(melody[i], &played));
    }

    mu_destroy(det);
    capture_close(mic);
    return 0;
}
