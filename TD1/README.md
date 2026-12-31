# TD1 – Read / Write

| Folder | Programs | What it covers |
|--------|----------|----------------|
| `01_echo` | `echo` | Writes its arguments to standard output |
| `02_read` | `read` | Copies standard input to standard output |
| `03_binary_io` | `write_number`, `read_number`, `write_struct`, `read_struct` | Raw binary data through a pipe, structure padding |

## Run

Build with `make` at the repository root, then:

```bash
./build/echo Hello everyone
./build/read < TD2/03_file_descriptors/donnees.txt
./build/write_number | od -x
./build/write_number | ./build/read_number
./build/write_struct | ./build/read_struct
```

`struct nopad` holds 10 bytes of data but takes 24 bytes on a typical 64-bit machine because of alignment padding.
