# Contributing

Thanks for your interest in contributing to `gdbasic`.

## Development setup

1. Install Rust (stable toolchain)
2. Ensure `g++` and `gdb` are available in your PATH
3. Build:

```bash
cargo build
```

4. Run checks:

```bash
cargo test
./examples/run_all.sh
```

## Pull request process

- Keep changes focused and small
- Update docs/examples when behavior changes
- Ensure local build and tests pass
- Open a PR with a clear description and rationale

## Code style

- Follow idiomatic Rust style
- Prefer explicit, readable transpiler logic over clever shortcuts
