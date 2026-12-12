# Permutation codes under the Kendall tau metric: new lower bounds

P(n, d) is the largest number of permutations of n symbols such that any two of them are at Kendall tau distance at least d. The Kendall tau distance between two permutations, written as sequences, is the number of pairs of symbols that appear in opposite relative order; equivalently, the least number of adjacent swaps that turns one sequence into the other. (For the convention that swaps adjacent values instead of adjacent positions, invert every codeword.)

These codes come from the rank-modulation scheme for flash memory. Minimum distance 3 means one adjacent-swap error can be corrected.

## Results

| n | d | code here | best lower bound in print | printed in |
|---|---|-----------|---------------------------|------------|
| 6 | 3 | **104** | 102 | Vijayakumaran, IEEE Commun. Lett. 20 (2016) |
| 7 | 3 | **609** | 588 | Buzaglo and Etzion, IEEE Trans. Inf. Theory 61 (2015) |

Both older values are still the ones quoted in Bereg, Bumpass, Haghpanah, Malouf and Sudborough (arXiv:2301.11423, 2023). The upper bounds in print are P(6,3) <= 116 and P(7,3) <= 716, so neither value is known exactly.

Each code is a plain text file in `codes/`, one permutation per line.

## Check it yourself

```
gcc -O2 -o kv verify.c
./kv codes/K6_3_104.txt     # n=6 size=104 ... min_Kendall_distance=3
./kv codes/K7_3_609.txt     # n=7 size=609 ... min_Kendall_distance=3
```

`verify.c` reads the file, checks that every line is a permutation of the same symbols and that no line repeats, and computes all pairwise distances straight from the definition. It shares no code with the search.

## How they were found

Local search for large independent sets in the graph whose vertices are the permutations and whose edges join pairs at distance less than d, in part restricted to unions of orbits of a small group of isometries (relabelling symbols, and reversal). The search was designed and run with an AI system (Claude). More cells and the search code will be added here.

Zeel Patel, 13 December 2026
