# Task: Build the LightBF Interpreter in C 🐱

## The language
LightBF works on a **buffer (tape) of 64 cells**. Each cell is an `unsigned char` (0-255, wraps around). A pointer starts at cell 0.

A program file is just a string of commands. **One character = one command.**

| Command | Meaning |
|---|---|
| `>` | shift pointer right (wraps to 0 after the last cell) |
| `<` | shift pointer left (wraps to the last cell from 0) |
| `+` | increase current cell by 1 |
| `-` | decrease current cell by 1 |
| `.` | print current cell as an ASCII character |
| `n` | print a newline |

Any other character is ignored.

## Part 1: Interpreter (C)
Write `lbf.c` that:
1. Takes a filename as `argv[1]` and reads it.
2. Loops over every character and runs it on the tape.

Hints: use `fgetc`, an array `unsigned char tape[64]`, an `int p`, and a `switch` inside a `while` loop.

Test it with `surprise.lbf`. Run it and see what it draws! 🎁

## Part 2: Your own ASCII art
Write `mine.lbf` that prints a cute picture (at least 5 lines).
Requirements:
- Uses at least 3 different cells (`>` and `<` must be used)
- At least 5 lines

Tip: ASCII codes: space=32, `*`=42, `/`=47, `\`=92, `_`=95, `o`=111.

## Grading
- Interpreter compiles with no warnings (`gcc -Wall`): 30%
- All commands work: 30%
- Wrapping at tape edges works: 20%
- Your art: 20%

Bonus: print an error if the file can't be opened.
