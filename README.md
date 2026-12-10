# Pure C Audio Engine

A simple waveform generator written in C. It synthesizes basic waveforms (sine, sawtooth, triangle) and exports them to a WAV file without external dependencies.

## Features

- **Waveforms:** Generates sine, sawtooth, and triangle waves.
- **Chunked processing:** Writes audio in small 1024-sample blocks to keep memory usage low.
- **WAV header patching:** Uses `fseek` at the end of the export to fill in the final file and data sizes (`ChunkSize` and `Subchunk2Size`) in the 44-byte RIFF header.

## Project Structure

- `main.c` – Sets up oscillator parameters (frequency, sample rate, duration) and runs the export.
- `osc.c` / `osc.h` – Oscillator math, waveform generation, and buffered writing.
- `wav.c` / `wav.h` – 44-byte WAV header struct and functions to initialize.
- `Makefile` – Build script.

## Build and Run

### Requirements
- `gcc` or `clang` (C99/C11)
- `make`

### Quick Start
1. Clone the repo and enter the directory:
   ```bash
   git clone <repo-url>
   cd pure-c-audio-engine
