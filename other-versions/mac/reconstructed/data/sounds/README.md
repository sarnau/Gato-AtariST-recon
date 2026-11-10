# Recovered Macintosh Sound Driver buffers

These are semantic decodes and playable previews of the 13 byte-exact sound
records embedded in Gato's CODE segments. The source records remain unchanged.

- `swMode` records start with `$FFFF` and contain big-endian
  `(count, amplitude, duration)` triplets followed by `(0, 0, 0)`. Durations
  are Macintosh ticks. The WAV/AIFF files synthesize those square waves.
- `ffMode` records start with mode 0 and a 16.16 fixed-point sampling count,
  followed by the original unsigned 8-bit `FreeWave` bytes. Their WAV files
  contain those bytes directly; AIFF previews contain the signed equivalent.

The format is independently confirmed by Consulair's supplied
`Examples I/DemoMusic.c` and the original Apple *Inside Macintosh*, Volume II,
Sound Driver chapter. Run `../../tools/decode_sounds.py` to rebuild every JSON,
WAV, and AIFF file.
