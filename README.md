# ToyShell

My little *toy* shell written in C (for learning how shells work).

## TODO

- [ ] Capture C-c (don't exit)
- [ ] move cursor left and right with arrow keys
- [ ] give subproc env vars
- [ ] ability to set env vars
- [ ] get previous return code with "echo $?"
- [ ] [input_processing] quotes as words
- [ ] [input_processing] handle scrolling
- [ ] [input_processing] {} shell expansion
- [ ] [input_processing] handle C-d
- [ ] [shell_builtins] chdir
- [ ] [shell_builtins] type
- [ ] autocomplete (send chars to stdin?)
- [ ] [stderr] proper error msg from subproc
- [ ] [input_processing] expand ~ to home
- [x] '\\' to avoid sending input with newline

## About the Repo

I have a project structure and Makefile which allows for running different entry points to the program. Directory structure of source files is inspired by Go:

```sh
|-- src/
|   |-- cmd/        # entry points (default = main.c)
|   |-- internal/   # internal libraries
```

### Using make

You can chose which target in `src/cmd/` to build and run as follows:

```sh
# <default> -> src/cmd/main.c
make            # build and run with <default> (clean first)
make run        # build and run with <default>
make run/file   # build and run with src/cmd/<file>.c
make build      # build with <default>
make dist/file  # build with src/cmd/<file>.c
```
