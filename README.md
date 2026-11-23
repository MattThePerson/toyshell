# ToyShell

My little *toy* shell written in C (for learning how shells work).

## TODO

- [ ] **ENVVARS** set using `NAME=value`
- [ ] [exec] **ENVVARS** pass to subpr
- [ ] Capture C-c (don't exit)
- [ ] move cursor left and right with arrow keys
- [ ] [input_processing] get previous return code with "echo $?"
- [ ] [input_processing] quotes as words
- [ ] [input_processing] handle scrolling
- [ ] [input_processing] {} shell expansion
- [ ] [input_processing] * shell expansion
- [ ] [input_processing] expand ~ as home
- [ ] [shell_builtins] type
- [ ] [shell_builtins] alias
- [ ] [exec] correct error return codes
- [ ] autocomplete (send chars to stdin?)
- [ ] sourcing from .rc files
- [ ] piping, >, >>
- [ ] command history
- [ ] cwd history
- [ ] [evaluation] of $() eg: `ls -l $(which apt)`
- [ ] "" and '' multilines until closed (also {} when used with ${})
- [ ] & (at end) to spawn as separate process
- [x] [input_processing] handle C-d
- [x] [input_processing] **ENVVARS** expand $ENV variables
- [x] # comments (disable)
- [x] [shell_builtins] chdir
- [x] '\\' to avoid sending input with newline

## Documenting stuff

### Error status codes

| desc                  | bash  | toysh             |
|-----------------------|-------|-------------------|
| non existant command  | 127   | 256 (errno 2)     |
| python3 -asd          | 2     | 512               |
| interrut fzf          | 130   | 33280 (errno 2)   |

### Shell builtins

```sh
type [-a]
cd [-, -n]
source
alias
echo        # optional: both exe and builtin
exit        # special (according to sh)
jobs/fg
set/unset
disown      # used after & to disown process
complete    # bash (maybe dont reimplement)
exec
```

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
