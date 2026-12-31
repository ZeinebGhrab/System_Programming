# TD2 – Pipe and dup

Use of `fstat`, `open`, `close` and named pipes. Build with `make` at the repository root.

## 1. File type of standard input (`01_file_type`)

`type` calls `fstat` on `STDIN_FILENO` and tests `st_mode` with the `S_IS*` macros.

```bash
./build/type                  # character device (terminal)
./build/type < /etc           # directory
./build/type < ./build/type   # regular file
```

## 2. Named pipe chat (`02_named_pipe`)

`serveur` creates the FIFO `versserveur` with `mknod` and prints what it reads. `client` writes its standard input into it.

Use two terminals on the same machine. Start the server first, and remove an old FIFO before each run.

```bash
# Terminal 1
cd TD2/02_named_pipe
rm -f versserveur
../../build/serveur

# Terminal 2
cd TD2/02_named_pipe
../../build/client
```

**Notes on the questions**

- *Server on another machine:* a FIFO's data stays inside one kernel. Even if both machines see the same file over a network file system, they do not share the pipe. Logging in with SSH to the server's machine puts both processes on the same kernel.
- *Several clients:* their messages are mixed in the order they are written. Each write of at most `PIPE_BUF` bytes is atomic, so a 256-byte block is not split.
- *Whole or binary files:* copy exactly the number of bytes returned by `read` until it returns 0, without treating the data as a string. A robust version also loops on partial writes.

```bash
# Terminal 1
../../build/serveur > received.bin
# Terminal 2
../../build/client < ../../build/type
# Check
cmp received.bin ../../build/type
```

## 3. File descriptors and dup (`03_file_descriptors`)

```bash
cd TD2/03_file_descriptors
../../build/lecture      # abcd
../../build/alias_open   # abcdabcd : each open() has its own file offset
../../build/alias_dup    # abcdefgh : dup() shares the file offset
```

## 4. Directory listing (`04_directory_listing`)

`myls` prints the type (`-`, `d`, `l`, `p`, `s`, `c`, `b`) and name of each entry, using `opendir`, `readdir`, `closedir` and `lstat`.

```bash
./build/myls                  # current directory
./build/myls . .. / /tmp
```

## 5. Going further (`05_going_further`)

### Two-way chat

`serveur_chat` and `client_chat` use two FIFOs and `fork()`. One FIFO per direction is needed: with a single shared one, a process could read back its own messages.

```bash
# Terminal 1
cd TD2/05_going_further/two_way_chat
rm -f versserveur versclient
../../../build/serveur_chat

# Terminal 2
cd TD2/05_going_further/two_way_chat
../../../build/client_chat
```

Press `Ctrl+D` in both terminals to end the chat.

### Not implemented yet

- Chat with N clients
- Client identifier byte to avoid receiving one's own messages
- `myls` options `-l` and `-R` (with `getopt`), permissions, dates and owner names
