*This activity has been created as part of the 42 curriculum by nhussene, vsimonpi.*

# push_swap

## Description

**push_swap** sorts a stack of integers using two stacks, `a` and `b`, and a
limited set of operations. The program prints to standard output the shortest
list of operations it can find so that `a` ends up sorted in ascending order
(smallest number on top), with `b` empty at the start and at the end.

The goal of the project is to discover **algorithmic complexity**, measured
here in **number of push_swap operations generated** (not the complexity of a
classical array-based sort). The binary embeds four strategies:

| Strategy | Option | Complexity (in operations) |
|----------|--------|----------------------------|
| Simple | `--simple` | O(n²) |
| Medium | `--medium` | O(n√n) |
| Complex | `--complex` | O(n log n) |
| Adaptive (default) | `--adaptive` | chosen according to the disorder |

### Operations

| Operation | Effect |
|-----------|--------|
| `sa` / `sb` / `ss` | Swap the first two elements of `a` / `b` / both stacks |
| `pa` | Take the top of `b` and put it on top of `a` |
| `pb` | Take the top of `a` and put it on top of `b` |
| `ra` / `rb` / `rr` | Rotate up (the first element becomes the last) |
| `rra` / `rrb` / `rrr` | Rotate down (the last element becomes the first) |

## Instructions

### Compilation

```bash
make         # builds ./push_swap (cc -Wall -Wextra -Werror, no relink)
make clean   # removes object files
make fclean  # removes object files and the executable
make re      # full rebuild
```

The libft is copied into the `libft/` folder and built by the Makefile.

### Execution

```bash
./push_swap [--simple | --medium | --complex | --adaptive] [--bench] <integers...>
```

The first argument is the top of stack `a`. Examples:

```bash
./push_swap 2 1 3 6 5 8
./push_swap --simple 5 4 3 2 1
ARG="4 67 3 87 23"; ./push_swap --complex $ARG | ./checker_linux $ARG
./push_swap --bench $ARG 2> bench.txt | ./checker_linux $ARG
```

Behavior:

- with no arguments, nothing is displayed;
- on error (non-integer argument, value outside the `int` range, duplicate),
  the program prints `Error` followed by a `\n` on the **standard error**;
- without a selector, the `--adaptive` strategy is used;
- every selector works for any input size and any disorder.

### Benchmark mode (`--bench`)

Written to **stderr** only, after sorting:

```
[bench] disorder: 49.93%
[bench] strategy: Adaptive / O(n√n)
[bench] total_ops: 7997
[bench] sa: 0 sb: 0 ss: 0 pa: 500 pb: 500
[bench] ra: 4840 rb: 1098 rr: 0 rra: 0 rrb: 1059 rrr: 0
```

## Algorithms

### Disorder metric

Measured **before any move**:

```
disorder   = inversions / pairs
inversions = number of pairs (i < j) with a[i] > a[j]
pairs      = n(n-1)/2
```

0 = sorted stack, 1 = reversed stack. The computation takes O(n²) time (not
counting push_swap operations) and O(1) space. Comparisons against the
thresholds are done with **integers** (`inversions * 100 < percent * pairs`),
which avoids any rounding error caused by floating-point numbers; the
percentage displayed with two decimals is also computed with integers.

### Rank indexing

Before sorting, each value is replaced by its **rank** (0 for the smallest,
n-1 for the largest), computed in O(n²) using a temporary array (ranks cannot
be written in place, otherwise the following comparisons would be wrong).
Ranks preserve the relative order of the values: sorting the ranks is the
same as sorting the original values, and the output (the list of operations)
is identical. It also allows bitwise operations (radix) without worrying about
negative numbers.

### Simple: selection sort (`--simple`, O(n²))

At each round, we find the minimum of `a` and its position, bring it to the top
with `ra` or `rra` (the shortest direction, depending on whether its position
is before or after the middle), then `pb`. Once `a` is sorted, everything in
`b` is brought back with `pa`. The minimums are pushed in ascending order, so
the last one pushed (the largest in `b`) is the first one brought back, and
each `pa` places it on top: `a` ends up ascending.

- **Complexity argument**: n rounds, each costing at most n/2 rotations plus
  1 `pb`, then n `pa`: at most ~n²/2 + 2n operations, i.e. O(n²).
- **Space**: O(n) (stack `b` can hold up to n elements).

### Complex: binary LSD radix sort (`--complex`, O(n log n))

On the ranks, for each bit from 0 to `max_bits - 1` (where `max_bits` is the
number of bits of `n - 1`):

1. we go through exactly the elements present at the start of the pass: bit
   equal to `1` → `ra` (stays in `a`), bit equal to `0` → `pb`;
2. everything in `b` is brought back with `pa`.

Each pass is stable, so after the last pass `a` is sorted.

- **Complexity argument**: `⌈log₂ n⌉` passes, each costing at most n
  (`ra`/`pb`) + n (`pa`) operations: at most 2n⌈log₂ n⌉, i.e. O(n log n).
- **Space**: O(n).

### Medium: chunk-based sort (`--medium`, O(n√n))

Sorting by **rank chunks**, in two phases.

**Chunk size**: `k = 2 × ⌈√n⌉`, computed without `sqrt` (we look for the
smallest `c` such that `c × c ≥ n`). This gives chunks of 20 for 100 numbers
and 46 for 500 numbers. We measured `√n`, `2√n` and `3√n`:

| Chunk size | 100 numbers (average) | 500 numbers (average) |
|------------|-----------------------|-----------------------|
| √n | 787 | 7425 |
| **2√n** (chosen) | **645** | **5779** |
| 3√n | 645 | 5806 |

**Phase 1: empty `a` into `b`, chunk by chunk.** We look at the top of `a`:

- if it belongs to the current chunk (rank `< limit`), `pb`; if it is in the
  lower half of the chunk (rank `< limit - k/2`), `rb` sends it to the bottom
  of `b`;
- otherwise, `ra` to move on to the next one.

Once `b` holds the whole chunk, the limit moves forward by `k`. At the end, `b`
is "pseudo-sorted": the large ranks of each chunk are near the top and the
small ones near the bottom, so the remaining maximum is always close to one end
of `b`. Without this `rb`, about 1,500 more operations would be needed for 500
numbers.

**Phase 2: bring everything back into `a`.** Thanks to the ranks, the maximum
of `b` is always `size_b - 1`. We find its position, bring it to the top by the
shortest path (`rb` if it is in the upper half, `rrb` otherwise), then `pa`. We
always bring back the largest remaining element, so `a` is rebuilt sorted.

- **Complexity argument**: there are `n / k ≈ √n / 2` chunks. For each chunk,
  all its elements are found within at most one full turn of `a` (at most n
  `ra`), i.e. at most `(n / k) × n = O(n√n)` rotations, plus at most 2
  operations (`pb`, `rb`) per element. In phase 2, each maximum is located in
  the zone of its chunk, near an edge: about k rotations are needed, plus one
  `pa`, i.e. roughly `n × k = O(n√n)`. Total: **O(n√n)**.
- **Space**: O(n) for stack `b`, O(1) extra.
- **Measurements** (random lists, `--medium`): 100 numbers, average 646 and
  maximum 687; 500 numbers, average 5,786 and maximum 5,997.

### Adaptive (`--adaptive`, default)

The strategy is chosen from the disorder measured at the start, using the
thresholds required by the subject:

| Disorder | Regime | Method used | Bound |
|----------|--------|-------------|-------|
| < 0.2 | Low | selection sort | O(n²) |
| 0.2 ≤ d < 0.5 | Medium | chunk-based sort | O(n√n) |
| ≥ 0.5 | High | radix sort | O(n log n) |

**How it works.** The disorder is computed right after parsing, before any
operation. The `sort_stack` function then chooses the method:

1. with a forced option (`--simple`, `--medium`, `--complex`), the method is
   the one requested;
2. in Adaptive mode, `sort_selector` compares the disorder to the thresholds,
   using integers (`inversions × 100 < threshold × pairs`);
3. the choice is stored in the `sign` field **before** checking whether the
   stack is already sorted, so that the benchmark always shows the right
   complexity;
4. if the stack is already sorted, no operation is printed;
5. otherwise, the chosen method is run.

**Why these methods for these thresholds.**

- **Low disorder (< 0.2)**: the stack is almost sorted. With selection sort,
  the minimum is then most often at the top or very close to it: there are few
  rotations, and the cost gets close to `2n` (n `pb` then n `pa`). The bound
  remains O(n²) in the worst case.
- **Medium disorder (0.2 to 0.5)**: selection sort would do too many rotations,
  but the disorder is not maximal. Chunks offer a good trade-off in O(n√n).
- **High disorder (≥ 0.5)**: radix sort always costs at most `2n⌈log₂ n⌉`
  operations, whatever the disorder. It is the safest method when the stack is
  heavily shuffled.

**Complexity of the dispatch**: O(n²) time for computing the disorder (without
any push_swap operation), O(1) space; the complexity in operations is that of
the chosen method.

**Special cases**:

- already sorted stack: 0 operations (the benchmark is still displayed);
- a single number: 0 pairs, so a disorder of 0 and 0 operations;
- options without numbers (`./push_swap --bench`): nothing is displayed.

## Performance targets

| Size | Pass | Good | Excellent |
|------|------|------|-----------|
| 100 random numbers | < 2000 | < 1500 | < 700 |
| 500 random numbers | < 12000 | < 8000 | < 5500 |

*Measured results (number of operations):*

| Result | 3 numbers | 5 numbers | 100 numbers | 500 numbers |
|--------|-----------|-----------|-------------|-------------|
| `Min:` | 1 | 1 | 629 | 5618 |
| `Max:` | 2 | 10 | 1084 | 6784 |
| `Avg:` | 1 | 8 | 952 | 6307 |

## Project structure

```
.
├── Makefile
├── libft/
├── push_swap.h
└── *.c      # parsing, operations, disorder, ranks, strategies
```

## Contributions

| Member | Contributions |
|--------|---------------|
| nhussene | `rank.c`, `sort_simple.c`, `sort_complex.c`, `push_swap_utils`, as well as the checking and proofreading of the scripts written by vsimonpi. Norminette compliance and testing were mainly done by nhussene. |
| vsimonpi | The 11 operations (`swap.c`, `push.c`, `rotate.c`, `rev_rotate.c`), parsing and error handling (`errors.c`, `options.c`, `check.c`, `parse.c`), `disorder.c`, `sort_medium.c`, `bench.c`. |

## Resources

- push_swap project subject
- Selection sort, radix sort (LSD), chunk-based sorting
- Bitwise operations

**Use of AI**: AI was used to review our code and point out logic errors and
edge cases (out-of-bounds reads, loop conditions, ranks), to explain the
bitwise operations of the radix sort, to suggest test sets (test main,
permutations), and to write this README. The code of the algorithms was
written and tested by us, and is understood by both members of the group.