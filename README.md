# gdbasic

`gdbasic` is a BASIC toolchain that transpiles BASIC to C++, compiles it to machine code, runs it, and can launch a debugger.

## What it does

- Transpile BASIC source to C++ using `basic.h` macros/runtime
- Compile generated C++ with `g++`
- The generated executable is a standalone native executable that can be run without `gdbasic`
- Run BASIC programs directly through the CLI
- Debug compiled BASIC programs via `gdb`

## Architecture

- `src/transpiler.rs` contains the BASIC→C++ transpiler
- `src/main.rs` contains the `gdbasic` CLI (`transpile`, `compile`, `run`, `debug`)
- `basic.h` is the BASIC runtime and macro layer used by generated C++

## Build

```bash
cargo build
```

Binary path:

```bash
./target/debug/gdbasic
```

## CLI usage

### Transpile

```bash
./target/debug/gdbasic transpile examples/hello/HELLO.BAS -o /tmp/hello.cpp
```

### Compile

```bash
./target/debug/gdbasic compile examples/hello/HELLO.BAS -o /tmp/hello_basic
```

### Run

```bash
./target/debug/gdbasic run examples/hello/HELLO.BAS
```

### Debug

```bash
./target/debug/gdbasic debug examples/hello/HELLO.BAS
```

## Validate all examples

```bash
./examples/run_all.sh
```

## Supported BASIC features (current)

- `LET`, assignment, `PRINT`, `INPUT`
- `IF ... THEN`, `GOTO`, `GOSUB`, `RETURN`
- `FOR ... TO ... [STEP ...]`, `NEXT`
- `DIM` numeric/string arrays
- `DATA`, `READ`, `RESTORE`
- `ON ... GOTO`, `ON ... GOSUB`
- `ON ERROR GOTO`, `RESUME`
- `END`, `STOP`, `TRON`, `TROFF`

## Notes

- `g++` and `gdb` must be available on PATH for `compile`/`debug` commands.
- Generated `.cpp` files are standard C++ and include `basic.h`.

## Community

- Contributing guide: `CONTRIBUTING.md`
- Code of conduct: `CODE_OF_CONDUCT.md`
- Security policy: `SECURITY.md`

## License

This project is licensed under the MIT License. See `LICENSE`.
