# JOTEST

JOTEST is checker library for JOT (Judge Operation Toolkit) and quartz-codes.
Its API is designed to be compatible with [testlib](https://github.com/MikeMirzayanov/testlib)
and easily be ported to other platforms.

# How to build

Before building, set the `CLANGPP_PATH` environment variable to a WASI-capable `clang++` executable.
Use `CLANGPP_ADDITIONAL_FLAGS` for optional compiler flags, such as `--sysroot`.
Quote individual arguments that contain spaces.

From the repository root, run:

```sh
uv run build
```

The build generates `gen/testlib.h` and compiles each `.cpp` under `src/examples/`
to a `.wasm` file under `gen/`, preserving any subdirectory structure.

# How to test

run command below.

```sh
uv run test
```

For now, test is not implemented so you cannot run test.

# License

JOTEST's original code is licensed under the [Apache License 2.0](LICENSE).
Portions derived from [testlib](https://github.com/MikeMirzayanov/testlib),
including those in the generated header and WASM examples, remain subject
to the [original testlib license](LICENSE-TESTLIB).
