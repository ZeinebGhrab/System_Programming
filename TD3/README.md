# TD3 – Buffering and fork

Build with `make` at the repository root. All commands start from the repository root.

## 1. System calls vs C library

| System calls (man section 2) | C library functions (man section 3) |
|------------------------------|-------------------------------------|
| `open`, `close`, `lseek`, `write`, `_exit` | `printf`, `fopen`, `fclose`, `fread`, `rewind`, `exit` |

System calls work with file descriptors and ask the kernel directly. The `stdio` functions work with `FILE *` streams, add user-space buffers and end up using system calls. `exit` flushes those buffers, `_exit` does not.

## 2. libc and buffers (`02_buffering`)

`buffer` writes `CHAINE1`, sleeps 3 seconds, then writes `CHAINE2`. The statement asks for a 1 second pause.

| Macro | Effect |
|-------|--------|
| `UTILISER_FPRINTF1`, `UTILISER_FPRINTF2` | use `fprintf` instead of `write` |
| `UTILISER_SORTIE_ERREUR1`, `UTILISER_SORTIE_ERREUR2` | write to standard error |
| `UTILISER__EXIT` | quit with `_exit` instead of `exit` |

```bash
rm -f build/buffer && make build/buffer CFLAGS+="-DUTILISER_FPRINTF1"
./build/buffer
./build/buffer 2>&1 | cat -u
```

Passing `CFLAGS+=` on the command line replaces the Makefile's own `CFLAGS`.

**The three buffering modes**

| Mode | When | Data is flushed |
|------|------|-----------------|
| Unbuffered | `stderr` | immediately |
| Line buffered | `stdout` on a terminal | at each `\n`, or at `exit` |
| Fully buffered | `stdout` into a pipe or file | when the buffer is full, or at `exit` |

`write` has no user-space buffer.

**Observed final output** (same on a terminal and through the pipe)

| Flags | `exit` | `_exit` |
|-------|--------|---------|
| none | `Hello World!` | `Hello World!` |
| `FPRINTF1` | ` World!Hello` | ` World!` |
| `FPRINTF2`, `SORTIE_ERREUR2` | `Hello World!` | `Hello World!` |
| `FPRINTF1`, `FPRINTF2`, `SORTIE_ERREUR2` | ` World!Hello` | ` World!` |

**Adding `\n` to the first string:** on a terminal, `Hello` now appears before the pause. Through a pipe nothing changes in the timing: it still waits in the buffer until `exit`.

## 3. Fork (`03_fork`)

`printf` without `\n` leaves the text in the buffer, and `fork` copies that buffer into the child, so it could be printed twice.

Three solutions:

1. Call `fflush(stdout)` before `fork` (implemented in `fork.c`).
2. Disable buffering with `setvbuf(stdout, NULL, _IONBF, 0)` before the first `printf`.
3. Print the first message to `stderr` with `fprintf`, as it is unbuffered.

```bash
./build/fork
```

## 4. Fork and redirection (`04_fork_redirect`)

`lance` prints the command, runs it in a child with its standard output redirected to a file (`dup2`, `execvp`), then reports how it ended.

```bash
./build/lance out.txt ls -l
cat out.txt
```

The command line is printed on the terminal, not into the output file.

### Not included yet

- A program calling `gen_segfault()` to test the error handling of `lance`
