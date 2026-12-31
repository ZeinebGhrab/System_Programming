# TD2 – Unix System Programming in C

Exercises on low-level I/O system calls, file types, file descriptors, directories and named pipes (FIFOs).

## Project structure

```
TD2/
├── Makefile
├── README.md
├── include/
│   └── utils.h                 # shared declarations (exit_if, struct nopad, ...)
├── lib/
│   └── utils.c                 # shared helper functions
├── 01_echo/
│   └── echo.c
├── 02_read/
│   └── read.c
├── 03_binary_io/
│   ├── write_number.c
│   ├── read_number.c
│   ├── write_struct.c
│   └── read_struct.c
├── 04_file_type/
│   └── type.c
├── 05_named_pipes/
│   ├── client_server/          # one-way: client -> server
│   │   ├── serveur.c
│   │   └── client.c
│   └── chat/                   # two-way, using fork()
│       ├── serveur_chat.c
│       └── client_chat.c
├── 06_file_descriptors/
│   ├── lecture.c
│   ├── alias_open.c
│   ├── alias_dup.c
│   └── donnees.txt             # input file for the three programs
└── 07_directory_listing/
    └── myls.c
```

## Build

Requirements: Linux, `gcc`, `make`.

```bash
make          # builds libutils.a and every program into build/
make clean    # removes build/ and the FIFOs
```

## Run

All commands start from the `TD2/` root. Some programs open files by relative path, so run them from the folder shown.

### 1. echo
Prints its arguments separated by spaces.
```bash
./build/echo Hello everyone
```

### 2. read
Copies standard input to standard output (stop with `Ctrl+D`).
```bash
./build/read
./build/read < 06_file_descriptors/donnees.txt
```

### 3. Binary I/O
The writers send raw bytes, the readers decode them through a pipe.
```bash
./build/write_number | od -x
./build/write_number | ./build/read_number
./build/write_struct | ./build/read_struct
```
`struct nopad` holds 10 bytes of data but takes 24 bytes on a typical 64-bit machine because of alignment padding.

### 4. File type of standard input
```bash
./build/type                                   # terminal
./build/type < 06_file_descriptors/donnees.txt # regular file
echo hi | ./build/type                         # pipe
```

### 5. Named pipes

Use two terminals, both in the same folder. Start the server first. The servers fail if the FIFOs already exist, so remove them before each run.

**One-way client/server**
```bash
# Terminal 1
cd 05_named_pipes/client_server
rm -f versserveur
../../build/serveur

# Terminal 2
cd 05_named_pipes/client_server
../../build/client
```

**Two-way chat**
```bash
# Terminal 1
cd 05_named_pipes/chat
rm -f versserveur versclient
../../build/serveur_chat

# Terminal 2
cd 05_named_pipes/chat
../../build/client_chat
```
Press `Ctrl+D` in both terminals to end the chat. Each source file also keeps a commented alternative version without `fork()`, which alternates between sending and receiving.

### 6. File descriptors
```bash
cd 06_file_descriptors
../build/lecture      # abcd
../build/alias_open   # abcdabcd : each open() has its own file offset
../build/alias_dup    # abcdefgh : dup() shares the file offset
```

### 7. Directory listing
A minimal `ls` that shows each entry's type (`-`, `d`, `l`, `p`, `s`, `c`, `b`).
```bash
./build/myls
./build/myls 05_named_pipes 06_file_descriptors
```
