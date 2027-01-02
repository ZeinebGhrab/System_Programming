# TD4 – Fork and unnamed pipes

Build with `make` at the repository root. All commands start from the repository root.

## 1 and 2. Unnamed pipe and pipe rules (`01_pipe`)

The parent writes `Hello World` into the pipe as many times as requested. The child prints what it reads.

```bash
./build/mypipe 10
./build/mypipe 10000
./build/mypipe 10000 &    # background job, completes with status 0
```

**Notes on the questions**

- Each process must close the end it does not use. If the parent keeps the read end open and the child stops reading, a parent writing more than the pipe can hold blocks forever.
- `mypipe.c` has the child read until end of file, so all the data is received.
- With a child that reads only once (at most 500 bytes) and exits, and with both unused ends closed, a parent still writing is killed by `SIGPIPE` (status 141 in the shell).

## 3. Upper case (`03_uppercase`)

The parent redirects its standard output to the pipe with `dup2` and runs `ps` with `execlp`. The child converts everything it reads to upper case.

```bash
./build/uppercase
```

## 4 and 5. Pipelines (`04_pipeline`)

`pipeline_common.h` holds `run_pipeline`, used by both programs. It returns the exit status of the last command, or `EXIT_FAILURE` with a message if a signal ended it.

`pipeline` runs the fixed commands `ls -l | tr -d '[:blank:]'`:

```bash
./build/pipeline
```

Variant `ls -l | grep .c | wc -l`:

```bash
make clean && make build/pipeline CFLAGS+="-DSIMPLER_VERSION"
./build/pipeline
```

`pipeline_args` takes the commands on the command line, separated by `--`:

```bash
./build/pipeline_args ls -l -- grep toto -- less
```
