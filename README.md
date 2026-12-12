# oops

A tiny arm64 kernel, written from scratch while learning how kernels work.
It runs on [notVM](https://github.com/ethandadev/notvm).

## What it does

- Prints text through the serial port
- Has a `print` function and a stack
- Is a simple interactable shell with 3 commands (`hello`, `help`, and `crash`)
- A kernel panic screen

## Run it

You need notVM built in `~/notvm`, plus LLVM and lld (`brew install llvm lld`).

```sh
sh run.sh
```

Quit with `Ctrl-A`, then `x`.

## Layout

| Path        | What's in it                        |
|-------------|-------------------------------------|
| `src/`      | the kernel                          |
| `practice/` | earlier exercises                   |
| `build/`    | built files (not tracked by git)    |
| `run.sh`    | build and boot                      |

## License

MIT
