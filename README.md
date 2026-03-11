# TB-3 Editor

A JUCE VST3/Standalone plugin for editing Roland TB-3 synthesizer parameters via SysEx MIDI.

![Platform](https://img.shields.io/badge/platform-macOS%20%7C%20Linux-blue)
![Format](https://img.shields.io/badge/format-VST3%20%7C%20Standalone-green)
![Language](https://img.shields.io/badge/language-C%2B%2B17-orange)

## Features

- Real-time control of all TB-3 synth parameters via SysEx
- **Synth section**: LFO, VCO, VCF, VCA with full ADSR envelopes
- **Effects section**: Distortion (25 types), EFX1 & EFX2 (11/12 effect types) with dynamic parameter labels that update per effect type
- **MIDI device selection**: choose input/output devices and request all parameters from the TB-3
- Bidirectional SysEx — send and receive parameter changes

## Screenshots

_Coming soon_

## Requirements

- CMake 3.22+
- Xcode (macOS) or GCC/Clang (Linux)
- JUCE submodule (included)

## Building

### macOS

```bash
git clone --recurse-submodules https://github.com/NicholasPratt/tb3_editor.git
cd tb3_editor
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

### Linux

```bash
sudo apt install libasound2-dev libcurl4-openssl-dev libfreetype6-dev \
                 libx11-dev libxcomposite-dev libxcursor-dev libxinerama-dev libxrandr-dev

git clone --recurse-submodules https://github.com/NicholasPratt/tb3_editor.git
cd tb3_editor
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

## Installation

Copy the built plugin to your VST3 folder:

| Platform | Path |
|----------|------|
| macOS    | `~/Library/Audio/Plug-Ins/VST3/` |
| Linux    | `~/.vst3/` |

The standalone app is at `build/TB3Editor_artefacts/Release/Standalone/`.

## TB-3 SysEx

Parameters are sent and received using Roland's SysEx format:

```
F0 41 10 00 00 7B 12 [addr] [data] [checksum] F7
```

Supports the full TB-3 parameter set including LFO, VCO, VCF, VCA, Distortion, EFX1, and EFX2. See [Unofficial TB-3 MIDI Implementation](https://github.com/mugenkidou/TB-3/blob/master/Unofficial_TB-3_MIDI_Implimentation.md) for the full reference.

## Project Structure

```
tb3_editor/
├── CMakeLists.txt
├── JUCE/                  # JUCE submodule
└── src/
    ├── PluginProcessor.cpp/h   # Audio processor, MIDI/SysEx handling
    ├── PluginEditor.cpp/h      # Main GUI (synth + effects sections)
    ├── TB3SysEx.cpp/h          # SysEx message builder/parser
    └── TB3Parameters.cpp/h     # Parameter definitions and APVTS layout
```

## License

MIT
