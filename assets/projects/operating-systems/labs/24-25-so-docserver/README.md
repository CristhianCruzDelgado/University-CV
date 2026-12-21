# Lab: docserver

Operating Systems, Universidad de La Laguna, 2024–2025.

A document server in C++ built in four stages with Linux system calls. Each folder is one version, with its own `Makefile`.

## Layout

- `version1/`: maps a file into memory with `mmap` and prints its content. `-x` rejects files larger than 1 KiB.
- `version2/`: serves the file over a TCP socket. The port comes from `-p`, from the `DOCSERVER_PORT` environment variable or defaults to 8080.
- `version3/`: serves any document of a base directory, chosen with `-b` or the `DOCSERVER_BASEDIR` environment variable, by the path of each request.
- `version3-modification/`: version 3 with a new `-q` option that limits the number of bytes sent.
- `version4/`: runs the programs under `bin/` with `fork`, `exec` and a pipe, and sends their output. The server passes the request to them in environment variables such as `REQUEST_PATH` and `REMOTE_IP`.

The `.txt` files are sample documents to serve.

## Build

Requires `g++` with C++23 support and `make`. From a version folder:

```shell
make        # builds ./docserver
make clean  # removes the build output
```

## Run

```shell
./docserver -h                       # help
./docserver archive.txt              # version 1
./docserver -v -p 8080 -b .          # versions 3 and 4
```

Then request a document from another terminal, for example with `nc localhost 8080` and the line `GET /archive.txt`.
