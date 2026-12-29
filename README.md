# minigrep

A minimal `grep` clone written in C. It prints every line of a file that
contains a given pattern, prefixed with its line number.

## Build

```sh
gcc -Wall -Wextra -o minigrep main.c
```

## Usage

```sh
./minigrep <pattern> <file>
```

Example:

```sh
$ ./minigrep include main.c
1: #include <stddef.h>
2: #include <stdio.h>
3: #include <stdlib.h>
4: #include <string.h>
```

## Features

- Case-sensitive substring search
- Line numbers for each match
- Handles lines of any length (the buffer grows as needed)
- Usage message and error reporting on `stderr`
