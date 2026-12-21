# Problem set 3: Algorithms

Two voting systems and a benchmark of three sorting algorithms.

Build:

```bash
gcc -Wall -o plurality plurality.c
gcc -Wall -o runoff runoff.c
gcc -Wall -o sort sort.c
```

## plurality

**Task:** an election where every voter chooses one candidate and the candidate with the most votes wins.
Ties are allowed: all the leaders are printed.

**How it works:** the candidates (from 1 to 9) come from the command-line arguments and are stored in an array of
`candidate` structs (`name`, `votes`). Votes are matched with the names ignoring the case. A vote for somebody who is not
on the ballot prints `Invalid vote.` and is not counted. At the end the highest number of votes is found and every
candidate with that number is printed.

```
$ ./plurality Alice Bob Charlie
Number of voters: 5
Vote: Alice
Vote: Bob
Vote: alice
Vote: Charlie
Vote: bob
Alice
Bob
```

## runoff

**Task:** an instant-runoff (ranked choice) election. Every voter ranks all the candidates. If nobody has more than
50% of the first choices, the candidate with the fewest votes is eliminated and those votes go to the next choice of
each voter. This repeats until there is a winner or a tie.

**How it works:** up to 9 candidates and up to 100 voters. `vote()` saves the rank of a voter in the table
`preferences[voter][rank]` and rejects unknown names and repeated candidates. `tabulate()` counts the votes of the best
candidate who is not eliminated. `print_winner()` checks the majority, `find_min()`, `is_tie()` and `eliminate()` remove
the weakest candidates.

```
$ ./runoff Alice Bob Charlie
Number of voters: 5
Voter 1:
Rank 1: Alice
Rank 2: Bob
Rank 3: Charlie
...
Winner: Bob
```

(With the ballots Alice>Bob>Charlie, Bob>Alice>Charlie, Charlie>Bob>Alice, Bob>Alice>Charlie, Alice>Bob>Charlie
Charlie is eliminated first, his vote goes to Bob, and Bob wins with 3 of 5 votes.)

## sort (benchmark)

**Task:** implement selection sort, bubble sort and merge sort, run them on three datasets and compare time and memory.

**Files:** `random_small.txt` (100 numbers), `random_medium.txt` (1 000 numbers), `random_large.txt` (10 000 numbers).
Run the program from the folder that contains these files.

**How it works:**
- `files_into_arrays()` loads a file into an `array` struct (`numbers`, `size`), `copy_array()` makes a separate copy for every algorithm.
- `calculate_time()` measures every sort with `clock()`; `calculate_memory()` reports the extra memory (0 bytes for the in-place sorts,
  `size * sizeof(int)` for the temporary array of merge sort).
- `is_sorted()` validates every result and `save_array()` writes the sorted numbers to `<size>_<algorithm>_sorted.txt`.
- The nine already sorted files are in the `sorted_files` folder, you can delete them and generate them again.

```
$ ./sort
========== SORTING BENCHMARK ==========

LARGE DATASET (10000 numbers)
Selection Sort: 0.089661 seconds
Bubble Sort:    0.167874 seconds
Merge Sort:     0.001408 seconds

========== AUXILIARY MEMORY ==========
...
LARGE DATASET (10000 numbers)
Selection Sort: 0 bytes
Bubble Sort:    0 bytes
Merge Sort:     40000 bytes

========== VALIDATION RESULTS ==========
Small - Selection   : PASSED
...
Large - Merge       : PASSED
```

The times depend on the computer. The expected result is always the same: all 9 checks are `PASSED`, and merge sort is
much faster on the large data (O(n log n) against O(n^2)) but needs extra memory.
