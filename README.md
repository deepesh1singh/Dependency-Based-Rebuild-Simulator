# Dependency-Based Rebuild Simulator

This project simulates a simple build/rebuild system using process creation in C.

It contains:
- `gendep.c`: generates a random dependency graph and writes it to `foodep.txt`
- `rebuild.c`: recursively rebuilds target modules using `fork()` + `exec()`
- `foodep.txt`: dependency description file
- `done.txt`: visited/rebuilt state written and read by processes

The implementation demonstrates core OS concepts:
- process creation (`fork`)
- process replacement (`exec`)
- parent-child synchronization (`waitpid`)
- file-based shared state between processes

---

## How It Works

### 1) Generate dependency graph
`gendep.c` creates a random directed acyclic dependency structure of `n` modules and stores it in `foodep.txt`.

File format:
- first line: total number of modules `n`
- next `n` lines: `module: dep1 dep2 dep3 ...`

Example:
```text
10
1:
2: 8
3: 1 8
...
```

### 2) Rebuild a target module
`rebuild.c` accepts a target module number:
- reads its dependencies from `foodep.txt`
- for each dependency not yet built, creates a child process
- child runs `rebuild` again for that dependency (`exec`)
- parent waits for completion (`waitpid`)
- marks current module as rebuilt in `done.txt`
- prints rebuild status

This gives a dependency-first (postorder) rebuild flow.

---

## Build and Run

Use GCC on Linux/WSL (or MinGW on Windows with POSIX support):

```bash
gcc -o gendep gendep.c
gcc -o rebuild rebuild.c
```

Generate dependencies (default `n = 10`):

```bash
./gendep
```

Or generate with custom `n`:

```bash
./gendep 15
```

Rebuild target module:

```bash
./rebuild 10
```

---

## Output Files

- `foodep.txt`
  - generated dependency graph
- `done.txt`
  - array-like state where each position indicates whether module is rebuilt
  - `'0'` = not rebuilt, `'1'` = rebuilt