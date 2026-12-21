# Simple Shell

A simple UNIX command line interpreter written in C for Holberton School.

## Description

`hsh` reads a command line, runs it and waits for the next one.
It aims to behave like `/bin/sh`, with the same output and error messages,
except that errors show the program name as given in `argv[0]`.

## Compilation

```sh
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 *.c -o hsh
```

## Usage

Interactive mode:

```
$ ./hsh
($) /bin/ls
($) exit
$
```

Non-interactive mode:

```
$ echo "/bin/ls" | ./hsh
```

## Errors

```
$ echo "qwerty" | ./hsh
./hsh: 1: qwerty: not found
```

## Manual

```sh
man ./man_1_simple_shell
```

## Authors

See the [AUTHORS](AUTHORS) file.
