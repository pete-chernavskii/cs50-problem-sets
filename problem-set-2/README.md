# Problem set 2: Arrays

Four small programs that work with strings and command-line arguments.

Build all of them:

```bash
gcc -Wall -o caesar caesar.c
gcc -Wall -o readability readability.c -lm
gcc -Wall -o scrabble scrabble.c
gcc -Wall -o substitution substitution.c
```

## caesar

**Task:** encrypt a message with Caesar's cipher: shift every letter by `k` positions, keep the case, leave digits,
spaces and punctuation unchanged.

**How it works:** `get_key()` reads the key as text and checks that it has only digits, then takes it modulo 26.
`get_string()` reads the message of any length. `get_crypted()` shifts the uppercase and lowercase letters separately.

**Run:** the key is typed after the program starts (it is not a command-line argument).

```
$ ./caesar
Enter Caesar's key: 3
plain text: Hello, World!
cipher text: Khoor, Zruog!
```

A key that is not a number prints `Invalid key!` and the program returns 1. A key larger than 25 works too (29 acts like 3).

## readability

**Task:** compute the grade level of a text with the Coleman-Liau index `0.0588 * L - 0.296 * S - 15.8`,
where `L` is the number of letters per 100 words and `S` is the number of sentences per 100 words.

**How it works:** `count()` goes through the text once and counts letters, sentences (`.`, `!`, `?`) and words.
A word is a group of characters between spaces that has at least one letter, so numbers are not counted as words.
`calculate_grade()` applies the formula and rounds the result, `print_grade()` prints it.

```
$ ./readability
...
PLS enter your text here: There are more things in Heaven and Earth, Horatio, than are dreamt of in your philosophy.
Your Grade is 9

PLS enter your text here: One fish. Two fish. Red fish. Blue fish.
Your grade before Grade 1
```

A grade of 16 or more prints `Your grade is 16+`. The text is read up to the first newline.

## scrabble

**Task:** two players type one word each, the points of the letters are added (A=1, B=3, C=3, D=2, ... Q=10, Z=10)
and the player with more points wins.

**How it works:** the points of the 26 letters are stored in the array `points`. `result()` sums the points of both words
(case does not matter). A word with anything other than letters is rejected with an error.

```
$ ./scrabble
Player 1 pls write your word - COMPUTER
Player 2 pls write your word - science
The player 1 win!
With the word - COMPUTER
Winner's score: 14
Loser's score: 11
```

Equal scores print `Lets call it a tie!`.

## substitution

**Task:** encrypt a message with a substitution cipher. The key is 26 different letters, the first one replaces `A`,
the second one replaces `B`, and so on.

**How it works:** `check_key()` makes sure the key has exactly 26 letters and no letter is repeated (case ignored).
`encrypt()` replaces every letter with the key letter and keeps the original case.

```
$ ./substitution NQXPOMAFTRHLZGECYJIUWSKDVB
plain text: Hello, World!
cypher text: Folle, Kejlp!
```

Invalid keys (wrong length, repeated letters, characters that are not letters, or no key at all) print an error and return 1:

```
$ ./substitution ABCDEFGHIJKLMNOPQRSTUVWXYA
Invalid key!
```
