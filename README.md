# First-Year C Programming

A collection of small C exercises. The current program, `add_two_num`, reads
two integers and prints their sum.

## Build

You need a C compiler and GNU Make. From the repository directory, run:

```sh
make
```

## Run

```sh
./add_two_num
```

Enter two integers separated by a comma (for example, `12, 34`). Whitespace
separation (for example, `12 34`) is also accepted. The program reports
malformed input, values outside the range of `int`, and sums that would
overflow.

## Test

```sh
make test
```

Remove the compiled program with `make clean`.
