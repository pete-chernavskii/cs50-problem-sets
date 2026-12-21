# Problem set 5: Data Structures

## inheritance

**Task:** simulate how the blood type alleles (A, B, O) are inherited through several generations of a family.

**How it works:** the family is a binary tree of `person` structs (two `parents` pointers and two `alleles`) created recursively with
`malloc`. The people of the oldest generation get random alleles, every other person gets one random allele from each parent.
`print_family()` prints the tree with indentation, and `free_family()` frees all the memory recursively. The struct `person` and
`print_family` come from the course, the rest is my code.

```bash
gcc -Wall -o inheritance inheritance.c
./inheritance
```

The result is random, for example:

```
Child (Generation 0): blood type BA
    Parent (Generation 1): blood type BA
        Grandparent (Generation 2): blood type BB
        Grandparent (Generation 2): blood type AO
    Parent (Generation 1): blood type AO
        Grandparent (Generation 2): blood type OA
        Grandparent (Generation 2): blood type OO
```

The number of generations is the constant `GENERATIONS` (3). On Linux the compiler prints a harmless warning about `_DEFAULT_SOURCE`,
it can be removed together with the `#define` line.

## speller (spell checker)

**Task:** load a dictionary into memory, read a text and print every word that is not in the dictionary, then print the time that every
step took.

**Files:** `speller.c` (the main program, based on the course code), `dictionary.c` (my implementation), `dictionary.h`.
Data: `dictionaries/large` (143 091 words), `dictionaries/small` (2 words), many texts in `texts/` and the correct list of misspelled words for every text in `keys/`.

**How it works:** the dictionary is a hash table of 26 linked lists, the hash function is the first letter of the word.
- `load()` reads the dictionary word by word and inserts every word at the beginning of its list.
- `check()` makes the word lowercase and looks for it in the list (the check is not case sensitive).
- `size()` returns the number of loaded words, `unload()` frees all the nodes.

```bash
cd speller
gcc -Wall -o speller speller.c dictionary.c
./speller texts/cat.txt                              # large dictionary
./speller dictionaries/small texts/cat.txt           # another dictionary
```

Expected output for `texts/cat.txt`:

```
MISSPELLED WORDS

WORDS MISSPELLED:     0
WORDS IN DICTIONARY:  143091
WORDS IN TEXT:        6
TIME IN load:         0.015541
TIME IN check:        0.000221
...
```

For `texts/aca.txt` the program finds 17 062 misspelled words in a text of 376 904 words. The list of misspelled words is
the same as in `keys/aca.txt` (the key has no timing lines). The times depend on the computer.

**Limitation:** with only 26 buckets the lists are long, so `check` needs several seconds for a large text (about 7 s for `aca.txt`).
