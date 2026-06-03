# Glukalka — ZX Spectrum Emulator

Glukalka lets you play ZX Spectrum games and programs on your modern computer. The ZX Spectrum was a popular home computer from the 1980s, and this program recreates it so you can run the original software today.

## What it can do

**Computers it recreates:**

- ZX Spectrum 48K and 128K
- Pentagon 128K
- Scorpion ZS 256

**Sound:**

- AY-3-8910 sound chip (used by the 128K and most games with music)
- Spectrum beeper (the simple built-in speaker)

**Joystick support:**

- Kempston, Sinclair, and Cursor joystick types

## Opening files

You can load games and programs from these file types:

| What it is | File extensions |
| ---------- | --------------- |
| Saved game state (snapshot) | `.SNA`, `.Z80` |
| Tape recording | `.TAP`, `.TZX`, `.WAV` |
| Floppy disk image | `.TRD`, `.FDI`, `.SCL` |

## Saving files

| What it saves | File extension |
| ------------- | -------------- |
| Game state (snapshot) | `.Z80` |
| Floppy disk image | `.TRD`, `.FDI` |
| Music recording | `.PSG` |

## Platforms

Glukalka runs on **Linux**, **Windows**, **macOS**, and **Android**.

## Building from source

### Linux

**Prerequisites:**

- Qt 6 (or Qt 5) development package — includes `qmake` and the widgets/gui modules
- ALSA development library
- A C++ compiler (GCC or Clang)

Install on Ubuntu/Debian:

```sh
sudo apt install qt6-base-dev libasound2-dev
```

Install on Fedora:

```sh
sudo dnf install qt6-qtbase-devel alsa-lib-devel
```

**Build and run:**

```sh
qmake glukalka3.pro
make
./glukalka3
```

### macOS

**Prerequisites:**

- Xcode Command Line Tools — provides the compiler and the OpenAL framework (no separate OpenAL install needed)
- Qt 6 (or Qt 5) via Homebrew

```sh
xcode-select --install
brew install qt
```

**Build and run:**

```sh
qmake glukalka3.pro
make
open glukalka3.app
```

## License

Glukalka is free software, distributed under the [GNU General Public License](https://www.gnu.org/licenses/gpl.html).

## Author

Dmitry Sanarin — dmitry@sanarin.ru
