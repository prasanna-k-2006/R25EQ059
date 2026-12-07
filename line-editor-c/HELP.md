# Line Editor Command Reference (`HELP.md`)

Every command operates on 1-based line numbers inside the in-memory document.

---

## Core Commands

### 1. Insert Line — `i <n> <text>`
Inserts `<text>` at line `n` (`1 <= n <= count + 1`), shifting existing lines down.
```text
> i 1 Hello world
Inserted at line 1.
> i 2 Second line
Inserted at line 2.
```

### 2. Delete Line — `d <n>`
Deletes line `n` (`1 <= n <= count`), shifting trailing lines up.
```text
> d 1
Deleted line 1.
> p
  1 | Second line
```

### 3. Edit Line — `e <n> <text>`
Replaces the entire content of existing line `n`.
```text
> e 1 Updated first line
Updated line 1.
```

### 4. Print Document — `p`
Displays every line with its 1-based line number.
```text
> p
  1 | Updated first line
```

### 5. Save File — `s <file>`
Writes the document to `<file>`.
```text
> s notes.txt
Saved 1 line(s) to 'notes.txt'.
```

### 6. Load File — `l <file>`
Loads lines from `<file>` (or pass `<file>` on startup: `.\editor.exe notes.txt`). If `<file>` is missing, your current document remains untouched.
```text
> l notes.txt
Loaded 1 line(s) from 'notes.txt'.
```

---

## Bonus Commands

### 7. Search — `f <word>`
Prints all line numbers and lines containing `<word>` (supports phrases too).
```text
> f line
  1 | Updated first line
Found 1 matching line(s).
```

### 8. Replace Across Document — `r <old> <new>`
Replaces all occurrences of `<old>` with `<new>` across the entire document.
```text
> r line entry
Replaced 1 occurrence(s) across document.
```

### 9. Replace on One Line — `rl <n> <old> <new>`
Replaces all occurrences of `<old>` with `<new>` on line `n` only.
```text
> rl 1 entry row
Replaced 1 occurrence(s) on line 1.
```

### 10. Line and Word Count — `c`
Prints the total number of lines and words in the document.
```text
> c
Lines: 1, Words: 3
```

### 11. Undo Last Action — `u`
Undoes the most recent insert, delete, edit, or replace action.
```text
> u
Undid last action.
```

---

## Utility Commands

### 12. Help — `h`
Prints the built-in command list.

### 13. Quit — `q`
Frees all allocated memory and exits the editor.
