# tree_modern_cpp

Simple C++23 tree-like directory printer. It walks a directory and prints a tree using line-drawing characters.

## Build

```sh
make build
```

## Run

```sh
./main
./main -L 2
./main --path=/path/to/dir
./main -L 3 --path=/path/to/dir
```

## Options

- `-L <number>`: Limit the maximum depth of printed entries
- `--path=<path>`: Directory to print (defaults to current directory)
