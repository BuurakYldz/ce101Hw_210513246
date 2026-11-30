# CE101 – LeetCode 121: Best Time to Buy and Sell Stock

**Student:** Ahmet Burak Yıldız · **Course:** CE101 – Algorithms and Computer Programming I (Fall 2026), Altınbaş University

Analysis and optimization of a C solution to
[LeetCode 121 – Best Time to Buy and Sell Stock](https://leetcode.com/problems/best-time-to-buy-and-sell-stock/).
The full answers to Questions 1–5 and the AI-use disclosure are in [`report.pdf`](report.pdf).

## Problem

Given the stock price on each day, buy once and sell once on a **later** day to get the
largest possible profit. If no profitable trade exists, the answer is `0`.

## Versions

| File | Idea | Time | Auxiliary space |
|------|------|:----:|:---------------:|
| `original.c` | Starter code: try every (buy, later sell) pair | O(n²) | O(n) |
| `optimized_time.c` | Precompute the cheapest price up to each day (`minSoFar[]`), then one pass over sell days | O(n) | O(n) |
| `optimized_space.c` | One pass with a single running minimum `minPrice` | O(n) | O(1) |

## Compile and run (GCC, C99)

```bash
gcc -std=c99 -Wall -Wextra original.c -o original
./original

gcc -std=c99 -Wall -Wextra optimized_time.c -o optimized_time
./optimized_time

gcc -std=c99 -Wall -Wextra optimized_space.c -o optimized_space
./optimized_space

# Question 3e – original maxProfit() with new inputs
gcc -std=c99 -Wall -Wextra tests/extra_tests.c -o extra_tests
./extra_tests

# Question 4d/4e – random cross-check of all versions + timing
gcc -std=c99 -Wall -Wextra -O2 tests/benchmark.c -o benchmark
./benchmark
```

On Windows, run `original.exe` etc. instead of `./original`.

## Tests

| Input | Why | Expected | original | optimized_time | optimized_space |
|-------|-----|:--:|:--:|:--:|:--:|
| `{7, 1, 5, 3, 6, 4}` | handout test 1 | 5 | 5 | 5 | 5 |
| `{7, 6, 4, 3, 1}` | handout test 2, falling prices | 0 | 0 | 0 | 0 |
| `{5}` | edge case: one price | 0 | 0 | 0 | 0 |
| `{9, 2}` | edge case: two prices, falling | 0 | 0 | 0 | 0 |
| `{3, 3, 5, 0, 0, 3, 1, 4}` | the minimum appears late | 4 | 4 | 4 | 4 |

`tests/benchmark.c` also compares all three versions on 2,000 random arrays (0 mismatches)
and times them for n = 1,000 … 100,000. At n = 100,000 the original took about 1.58 s and the
one-pass version about 0.00008 s (GCC 13.3.0 `-O2`, Linux x86_64; timings vary by machine).

## File inventory

```
ce101-leetcode-121/
├── original.c              starter program, unchanged
├── optimized_time.c        O(n) time version (prefix-minimum array)
├── optimized_space.c       O(n) time, O(1) space version
├── tests/
│   ├── extra_tests.c       original maxProfit() + new test inputs (Q3e)
│   └── benchmark.c         random cross-check and timing (Q4)
├── screenshots/
│   ├── test_original.png   compile + run of original.c
│   ├── extra_tests.png     new tests on all versions
│   └── benchmark.png       cross-check and timing run
├── report.pdf              written report (Q1–Q5, AI disclosure)
└── README.md
```

## AI use

Claude (Anthropic) was used as a learning assistant; all code was compiled and tested,
and the details of how advice was checked are in the AI-use disclosure section of `report.pdf`.
