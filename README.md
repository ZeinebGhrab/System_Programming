# System Programming

Practical sessions (TD) on Unix system programming in C. TDs are grouped by topic rather than by class session.

## Contents

| TD | Topic | Status |
|----|-------|--------|
| [TD1](TD1/) | Read / Write | Added |
| [TD2](TD2/) | Pipe and dup | Added |
| [TD3](TD3/) | Buffering and fork (process management) | Added |
| [TD4](TD4/) | Process composition: fork and unnamed pipes | Added |
| TD5 | Signals and shared memory | Not added yet |
| TD6 | Threads and concurrency | Not added yet |

## Layout

```
.
├── Makefile        # builds every TD
├── include/        # utils.h, shared by all TDs
├── lib/            # utils.c
├── TD1/
├── TD2/
├── TD3/
└── TD4/
```

## Build

Requirements: Linux, `gcc`, `make`.

```bash
make          # builds libutils.a and every program into build/
make clean    # removes build/ and the FIFOs
```

Run instructions are in each TD's README. All commands start from the repository root unless stated otherwise.
