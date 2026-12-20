# MAGI-CAT

Minimal clone of Unix `cat` in C++ using raw POSIX `open()`, `read()`, `write()`, and `close()`.

## Usage

```bash
make
make test
./bin/magi-cat <target_file>
```

## Build

```bash
git clone https://github.com/XcrusoX/MAGI-CAT.git
cd MAGI-CAT
make
```

## How It Works

- Opens the target file read-only with `open()` and streams in 4 KiB (`4096`-byte) chunks.
- Handles partial `write()` loops and retries `EINTR` on both `read()` and `write()`.
- Reports `errno` failures to `stderr` and exits non-zero on I/O errors.
