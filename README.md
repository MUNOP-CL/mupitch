# μpitch

**by μNOP™**

A small C library that listens to an instrument and tells you which note was played,
plus a terminal app that compares it with the notes written on a staff.

> Status: early development. Nothing works yet — follow the roadmap below.

## Layout

```
include/mupitch.h   public API of the library
src/                library code (pitch detection, note conversion)
app/                terminal app + ALSA microphone capture
tests/              tests, no framework needed
```

## Build

Requirements: Linux, `gcc`, `make` (later: `libasound2-dev` for ALSA).

```
make          # library (build/libmupitch.a) + app (build/mupitch-check)
make test     # run tests
make clean
```

## Roadmap

1. [ ] Note conversion (src/notes.c) + tests pass
2. [ ] Pitch detection with autocorrelation (src/pitch.c), tested with a sine wave
3. [ ] Microphone capture with ALSA (app/capture.c)
4. [ ] Tuner: print note name + cents live
5. [ ] Compare against a melody, show right/wrong
6. [ ] Draw the staff in the terminal
7. [ ] Later: YIN, load melodies from a file, chords

## License

The code is licensed under the terms in [LICENSE](LICENSE).

## Trademark

μNOP™ and the μNOP logo are trademarks of μNOP (munop). The license covers the
code only; it does not grant permission to use the μNOP name or logo.
