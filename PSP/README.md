# osu!lazer PSP

This directory contains the **community-made, native PSP client**. It is not
the official osu!lazer application and does not run the .NET/ osu!framework
desktop runtime.

## Build requirements

- PSPDEV / PSPSDK
- MIPS Allegrex GCC toolchain
- `psp-config`, `mksfo`, and `pack-pbp`

With the toolchain on `PATH`:

```sh
cd PSP
make clean
make
```

The build output is `PSP/EBOOT.PBP`.

## Supported in the native MVP

- PSP-3000 480x272 boot/menu screen
- 661-compatible PSP main thread and exit callback
- PSP controller and analog-stick input
- Shared `.osu` parser
- 4K-10K mania column and long-note data
- Timing points and metadata parsing
- Static mania/basic/catch judgement helpers
- Size-limited beatmap loading

OSZ extraction and audio decoding are not yet complete. The loader validates
the ZIP signature and refuses unsupported archives rather than falsely
claiming playback support.
