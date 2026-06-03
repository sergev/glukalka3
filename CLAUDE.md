# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project Overview

Glukalka is a ZX Spectrum 48K/128K emulator (plus Pentagon 128K and Scorpion ZS 256 clones), written in C++ with a Qt GUI. It runs on Linux, macOS, Windows, and Android.

Author: Dmitry Sanarin (dmitry@sanarin.ru). Sources imported from http://www.sanarin.ru/glukalka/

## Build System

The project uses Qt's qmake:

```sh
qmake glukalka3.pro
make
```

For a release build:

```sh
qmake CONFIG+=release glukalka3.pro
make
```

### Platform dependencies

**Linux** — requires ALSA (`-lasound`):

```sh
sudo apt install qt6-base-dev libasound2-dev   # Debian/Ubuntu
sudo dnf install qt6-qtbase-devel alsa-lib-devel  # Fedora
```

Run: `./glukalka3`

**macOS** — requires Qt (Homebrew); OpenAL ships with the OS:

```sh
brew install qt
```

Run: `open glukalka3.app`

## Platform-Specific Audio Backends

The `.pro` file selects the audio backend at compile time based on the target platform:

| Platform | Backend | Source | Preprocessor define |
|----------|---------|--------|---------------------|
| Linux    | ALSA    | `oss.cpp` | `LINUX` |
| macOS    | OpenAL  | `openal.cpp` | `MACOSX` |
| Solaris  | Sun audio | `solaris.cpp` | `SOLARIS` |
| Android  | (inline) | `android_io.cpp` | `ANDROID` |

The `MULTIMEDIA` define is set when Qt's multimedia module is available. The `OPENGL` define enables hardware-accelerated rendering via `qtgl.h` (Qt5 and earlier only).

## Architecture

The codebase is split into two main layers:

**Emulation core** (`emulate.cpp`, `emulate.h`)
- Self-contained Z80 CPU + hardware emulation
- ROM images are compiled in as C++ arrays: `48.rom.cpp`, `128.rom.cpp`, `128p.rom.cpp`, `trdos.rom.cpp`, `scorpion.rom.cpp`
- Bootstrap Z80 snapshots embedded similarly: `aaaa.z80.cpp`, `aaa_scorp.z80.cpp`, `TapeLoad128.z80.cpp`
- Default disk image embedded: `disk048.trd.cpp`
- Exposes a C API declared in `emulate.h` (e.g. `init()`, `timerfunc()`, `open_file()`, `SaveZ80()`, `FillKeybp()`)
- File I/O is abstracted through `android_io.h`/`android_io.cpp` so the same code compiles for Android

**Qt frontend** (`qt.cpp`, `MyClass.h`)
- `MyClass` (subclass of `QObject`) is the main controller — toolbar actions, dialogs, settings
- `paint_area1` (subclass of `QWidget`) renders the Spectrum screen and handles keyboard/mouse input
- `soundthreadclass` (subclass of `QThread`) drives audio output on a background thread
- `MyMainWindow` handles window resize and close events
- When `OPENGL` is defined, `qtgl.h` provides an alternate OpenGL paint area

**Key data flow:**
1. `timerfunc()` in the emulation core advances the CPU and generates one frame of video/audio data
2. The Qt timer calls `timerfunc()` at ~50 Hz; the resulting pixel buffer is retrieved via `getVM()` and painted by `paint_area1::paintEvent`
3. Key events in `paint_area1` update the `KeybPortType` port structs obtained from `FillKeybp()`
4. The sound thread calls `play()` (implemented in the platform audio file) with buffers from `GetSoundBuffer()`

## Supported File Formats

- Snapshots: `.SNA`, `.Z80` (load); `.Z80` (save)
- Tape: `.TAP`, `.TZX`, `.WAV`
- Disk: `.TRD`, `.FDI`, `.SCL` (load); `.TRD`, `.FDI` (save)
- Music dump: `.PSG` (save)
