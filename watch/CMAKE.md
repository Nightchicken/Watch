# CMakeLists.txt

Thin CMake wrapper around `arduino-cli` so editor compile plugins (e.g. `vim-dispatch`, `AsyncRun`, `overseer.nvim`) can drive the Arduino/ESP32 build.

## Targets

| Target        | What it does                                               |
|---------------|------------------------------------------------------------|
| `build`       | Default (`ALL`) — runs `compile`                           |
| `compile`     | `arduino-cli compile` for FQBN `esp32:esp32:esp32c3`       |
| `upload`      | Compiles then uploads to `/dev/ttyACM0`                    |
| `monitor`     | Opens `arduino-cli` serial monitor                         |
| `clean-build` | Removes the build directory                                |

## Usage

```sh
cmake -S . -B build
cmake --build build              # compile
cmake --build build --target upload
cmake --build build --target monitor
```

## Configuration

Override at configure time:

```sh
cmake -S . -B build -DFQBN=esp32:esp32:esp32c3:CDCOnBoot=cdc -DPORT=/dev/ttyACM0
```

`FQBN` and `PORT` defaults mirror `sketch.yaml`. Change them there and in `CMakeLists.txt` to keep parity, or edit the top of `CMakeLists.txt` directly.

## clangd integration

`arduino-cli compile` writes `compile_commands.json` into the build tree at
`build/build/compile_commands.json`. The project's `.clangd` sets
`CompilationDatabase: build/build` so clangd reads it directly — **do not add
a `compile_commands.json` symlink in the sketch root**, since `arduino-cli`
treats every file in the sketch directory as a source and will abort the
build if it encounters a dangling symlink there.
