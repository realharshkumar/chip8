# CHIP-8 Emulator

A CHIP-8 interpreter written in C++ with SDL3, with display, keyboard input and sound.

## Requirements

- C++17 compiler
- SDL3
- CMake 3.16+ (or g++ and pkg-config for `compile.sh`)

## Build

```bash
git clone https://github.com/realharshkumar/chip8
cd chip8
```

With CMake:

```bash
cmake -S . -B build
cmake --build build
```

Or with g++:

- **Linux**

  ```bash
  bash compile.sh
  ```

- **Other operating systems**

  Run the equivalent g++ command for your OS.

## Run

```bash
./build/chip8 storage/Tetris.ch8
```

## Controls

```
Keyboard        CHIP-8
1 2 3 4         1 2 3 C
Q W E R         4 5 6 D
A S D F         7 8 9 E
Z X C V         A 0 B F
```

## Project Structure

| Path | Contents |
|---|---|
| `main.cpp`, `driver.*` | Entry point and main loop |
| `interpreter/` | Instruction decode and execution |
| `memory/` | 4 KB RAM, font and ROM loading |
| `registers/` | Registers, timers and stack |
| `io/` | Display, keyboard and speaker |
| `storage/` | Sample ROMs |
| `test_suite/` | Test ROMs |