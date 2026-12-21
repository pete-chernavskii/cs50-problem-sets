# CS50 Problem Sets (C)

My solutions of problem sets 2 to 5 of Harvard's CS50 (Introduction to Computer Science), written in C.
Every problem set has its own README with the build command, the way to run it and the expected output.

| Problem set | Topic | Programs |
|---|---|---|
| [Problem set 2](problem-set-2) | Arrays, strings, command-line arguments | `caesar`, `readability`, `scrabble`, `substitution` |
| [Problem set 3](problem-set-3) | Algorithms, sorting, voting systems | `plurality`, `runoff`, `sort` (benchmark of three sorting algorithms) |
| [Problem set 4](problem-set-4) | Memory, files, images and sound | `filter` (BMP filters), `recover` (JPEG recovery), `volume` (WAV volume) |
| [Problem set 5](problem-set-5) | Data structures, hash tables, dynamic memory | `inheritance` (family tree), `speller` (spell checker) |

## How to build

Every program is a normal C program. On Linux, macOS or Windows (WSL / MinGW) with `gcc`:

```bash
gcc -Wall -o caesar caesar.c          # add -lm when the program uses math.h (readability, filter, volume)
```

The exact command for every program is written in the README of its problem set.
Compiled files (`.exe`, executables) are not stored in the repository.

## Notes

- I did not take CS50 as an enrolled student. I solved the problem sets myself while studying,
  so these are my own solutions, not official ones. They are not guaranteed to be "correct" answers:
  they are my interpretation of the problems and my way of solving them.
- Programs that use code from the course (`bmp.h`, `Speller` main file, the `person` struct and
  `print_family` in `inheritance.c`) say so in their comments.
- The input files (`random_*.txt`, `card.raw`, `input.wav`, `.bmp` images, dictionaries and texts) are included
  so every program can be run right away.