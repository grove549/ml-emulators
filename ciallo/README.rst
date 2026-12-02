# Ciallo

Canon EOS 6D / Magic Lantern shutter sound module.

Plays an embedded 48 kHz mono "Ciallo" sample when the shutter is released.
No SD-card audio file is required.

## Menu

`Ciallo`

- `Enable` - OFF / ON
- `Trigger` - Shutter / Full press / Full release
- `Volume` - 1-10
- `Test` - play now
- `Reset settings`

`Shutter` means a photo is actually taken. `Full press` / `Full release` use the
shutter button events instead.

## Install

```text
ML/modules/ciallo.mo
```

Open `Ciallo` from the ML menu. The default trigger is `Shutter`.

## Build

Place this directory under a Magic Lantern source tree, then:

```sh
make -C modules/ciallo -j4
```

Output:

```text
modules/ciallo/build/ciallo.mo
```

## Audio

The embedded sample is a generated voice placeholder, not an official voice
clip. To use your own recording, replace `ciallo_pcm.h` with a 48 kHz mono
16-bit PCM array and rebuild.

The module uses the 6D ASIF DAC path:

- `SetSamplingRate(48000, 1)`
- `MEM(0xC0920210) = 4`
- `PowerAudioOutput()`
- `audio_configure(1)`
- `SetAudioVolumeOut(1..10)`
- `StartASIFDMADAC(...)`

## Notes

- Target: Canon EOS 6D / firmware 6D.116.
- The module does not record audio.
- It refuses to play while Canon audio is already busy (`beep_playing`).
- A photo trigger uses `CBR_PRE_SHOOT`; pressing/releasing the shutter button
  uses `CBR_KEYPRESS`.
