# Simple Line Editor in C

Command-line line editor written in C11 for **Activity 7: Build a Simple Line Editor in C** (Portfolio Building, 3rd Semester CSE).

## Team Members
- **Prasanna Karagar** (Roll No: `R25EQ059`, GitHub: [@prasanna-k-2006](https://github.com/prasanna-k-2006))
- **Srihariprasad**
- **Rahul**

## Features Implemented

### Core Features
- **Insert line (`i <n> <text>`):** Inserts text at any valid line (`1` to `count + 1`), shifting lower lines down.
- **Delete line (`d <n>`):** Removes a line (`1` to `count`), freeing memory and shifting lines up (supports deleting the only line).
- **Edit line (`e <n> <text>`):** Replaces the text of an existing line.
- **Display document (`p`):** Prints all lines with 1-based line numbers.
- **Save & Load (`s <file>`, `l <file>`):** Writes to `.txt` files and loads from files either interactively or via startup argument (`.\editor.exe <file>`).

### Bonus Features
- **Search (`f <word>`):** Finds and prints every line number matching a word or phrase.
- **Find and Replace (`r <old> <new>`, `rl <n> <old> <new>`):** Replaces occurrences across the whole document or on a single line.
- **Line and Word Count (`c`):** Computes total lines and words in memory.
- **Single-Step Undo (`u`):** Reverts the last insert, delete, edit, or replace operation.

### Input Validation & Robustness
- Rejects out-of-range line numbers, non-numeric arguments (`strtol`), empty documents, missing files (preserving current document), unknown commands, and oversized input lines cleanly without crashing.

## Data Structure Choice
We use a **dynamic array of heap-allocated string pointers (`char** lines`)** inside a `Document` struct (`lines`, `count`, `capacity`, `undo`):
- **Insert / Delete:** `O(n)` pointer shifts (`8` bytes per line) without copying string contents.
- **Access:** `O(1)` direct 1-based lookup (`lines[n - 1]`) for display, edit, search, and replace.
- **Memory:** Exact `strlen + 1` per line and dynamic `realloc` growth (`capacity * 2`) with zero fixed line-count limit.
- **Undo:** Clean `UndoState` snapshot captures the array before any mutation.

## Compile & Run on Windows (PowerShell + gcc)

```powershell
gcc -Wall -Wextra -std=c11 editor.c -o editor.exe
.\editor.exe
```

To open a file immediately on startup:
```powershell
.\editor.exe notes.txt
```

See [HELP.md](./HELP.md) for examples of every command.

## Project Structure

```text
line-editor-c/
├── editor.h      # Struct definitions and function declarations
├── editor.c      # Core editor, file I/O, bonus features, and CLI loop
├── HELP.md       # Command syntax, examples, and expected output
├── README.md     # Project documentation and build instructions
└── .gitignore    # Ignores compiled binaries and temporary test files
```
