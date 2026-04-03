*This activity has been created as part of the 42 curriculum by aalshoub, tobeidat.*

---

# Push_swap

> Sort integers on a stack using the minimum possible number of operations.

---

## Description

**Push_swap** is an algorithmic project from the 42 curriculum. The task is to sort a list of integers placed on a stack `a`, using a second auxiliary stack `b`, with a restricted set of operations — and to do so in as few moves as possible.

The challenge is not simply sorting: it is sorting **efficiently** under hard constraints. The project forces you to understand algorithmic complexity from first principles, not as an abstract concept, but as something you feel every time your operation count exceeds the benchmark.

### Allowed Operations

| Operation | Effect |
|-----------|--------|
| `sa` | Swap the top 2 elements of stack `a` |
| `sb` | Swap the top 2 elements of stack `b` |
| `ss` | `sa` + `sb` simultaneously |
| `pa` | Push top of `b` onto `a` |
| `pb` | Push top of `a` onto `b` |
| `ra` | Rotate `a` upward (top becomes bottom) |
| `rb` | Rotate `b` upward |
| `rr` | `ra` + `rb` simultaneously |
| `rra` | Reverse rotate `a` (bottom becomes top) |
| `rrb` | Reverse rotate `b` |
| `rrr` | `rra` + `rrb` simultaneously |

### Performance Benchmarks

| Input Size | Pass | Good | Excellent |
|------------|------|------|-----------|
| 100 numbers | < 2000 ops | < 1500 ops | < 700 ops |
| 500 numbers | < 12000 ops | < 8000 ops | < 5500 ops |

---

## File Structure

```
push_swap/
├── main.c              → Entry point, argument parsing, strategy dispatch
├── push_swap.h         → All types, structs, and function prototypes
├── Makefile
│
├── — Parsing —
├── parse_flag.c        → Detect --simple / --medium / --complex / --adaptive / --bench
├── parse_number.c      → Convert argv strings to integers with overflow detection
├── parse_utils.c       → Validation helpers (duplicates, range check)
│
├── — Stack Infrastructure —
├── stack_build.c       → Initialize stacks from parsed input
├── assign_index.c      → Coordinate compression (map values to [0..n-1] indices)
├── index_utils.c       → Index lookup utilities
├── free_stack.c        → Memory deallocation
├── utils.c             → General helpers
│
├── — Operations —
├── push.c              → pa / pb
├── swap.c              → sa / sb / ss
├── rotate.c            → ra / rb / rr
├── reverse_rotate.c    → rra / rrb / rrr
│
├── — Sorting Algorithms —
├── simple_sort.c       → O(n²)     — Selection sort adaptation
├── medium_sort.c       → O(n√n)    — Chunk-based sort
├── complex_sort.c      → O(n log n) — LSD Radix sort
├── adaptive_sort.c     → Adaptive  — Selects strategy based on disorder
│
├── — Metrics & Benchmarking —
├── disorder.c          → Computes disorder score [0.0 .. 1.0]
├── benchmark.c         → --bench mode output logic
└── benchmark_utils.c   → Operation counters and type breakdown
```

---

## Instructions

### Compilation

```bash
make        # Build push_swap binary
make clean  # Remove object files
make fclean # Remove objects + binary
make re     # Full rebuild
```

### Usage

```bash
# Basic sort (adaptive by default)
./push_swap 4 67 3 87 23

# Force a specific strategy
./push_swap --simple   5 4 3 2 1
./push_swap --medium   $(shuf -i 0-999 -n 100)
./push_swap --complex  $(shuf -i 0-999 -n 500)
./push_swap --adaptive $(shuf -i 0-999 -n 500)

# Benchmark mode (shows disorder, strategy, op count, op breakdown to stderr)
./push_swap --bench $(shuf -i 0-9999 -n 500) 2> bench.txt

# Verify correctness with checker
ARG="4 67 3 87 23"
./push_swap $ARG | ./checker_linux $ARG

# Count operations for 500 numbers
shuf -i 0-9999 -n 500 > args.txt
./push_swap $(cat args.txt) | wc -l
```

### Error Cases

```bash
./push_swap 1 two 3       # → Error (non-integer)
./push_swap 1 2 2         # → Error (duplicate)
./push_swap 99999999999   # → Error (out of int range)
./push_swap               # → (no output, no error)
```

---

## Algorithm Design

### Prerequisite: Coordinate Compression

Before any sorting begins, all integer values are replaced by their **rank indices** — integers in the range `[0 .. n-1]`. This is done in `assign_index.c`.

**Why:** This decouples the sorting logic from the actual values. The algorithms operate purely on positions (0, 1, 2 ... n-1), which makes index-based logic like radix sort clean and correct regardless of the input distribution.

```
Input:   [42, -7, 100, 3]
Indices: [ 2,  0,   3, 1]   (rank in sorted order)
```

---

### Disorder Metric

Defined in `disorder.c`. Computed **before any operations** as required by the subject.

```
disorder = mistakes / total_pairs

where:
  total_pairs = n * (n-1) / 2        (all unique pairs)
  mistakes    = count of pairs (i,j) where i < j but a[i] > a[j]
```

- `disorder = 0.0` → already sorted
- `disorder = 1.0` → fully reversed (worst case)
- Range: `[0.0, 1.0]`

The adaptive algorithm uses this value to select the most cost-efficient strategy at runtime.

---

### Strategy 1 — Simple Sort — O(n²)

**File:** `simple_sort.c`  
**Flag:** `--simple`  
**Complexity Class:** O(n²) push_swap operations

#### Algorithm: Selection Sort Adaptation

The classic selection sort logic mapped to stack operations.

**Phase 1 — Drain stack A to 3 elements:**

```
while (a->size > 3):
    find the position of the minimum element in A
    move it to the top using ra or rra (whichever is shorter)
    pb → push it to B
```

Finding the minimum is O(n) per iteration. Moving it to top costs at most `n/2` rotations. Over `n - 3` iterations, this yields O(n²) total operations.

**Rotate direction decision:**
```c
if (pos <= size / 2)
    use ra  (rotate forward, pos times)
else
    use rra (rotate backward, size - pos times)
```
This halves the average rotation cost.

**Phase 2 — Sort the remaining 3 elements in A directly:**

All 6 permutations of 3 elements are handled with a hardcoded decision tree:

| State (top, mid, bot) | Operations |
|------------------------|------------|
| Sorted | — |
| top > mid, top < bot | `sa` |
| top > mid, mid > bot | `sa` → `rra` |
| top > mid, top > bot, mid < bot | `ra` |
| top < mid, mid > bot, top < bot | `sa` → `ra` |
| top < mid, mid > bot, top > bot | `rra` |

At most 2 operations for any configuration.

**Phase 3 — Pull everything back from B to A:**
```
while (b->size > 0):
    pa
```
Elements were pushed in ascending order (smallest first), so pulling them all back gives a sorted A in descending push order → ascending final state.

---

### Strategy 2 — Medium Sort — O(n√n)

**File:** `medium_sort.c`  
**Flag:** `--medium`  
**Complexity Class:** O(n√n) push_swap operations

#### Algorithm: Chunk-Based Sort

Divide the index space `[0, n-1]` into chunks of size `√n`, push each chunk to B, then reconstruct A in sorted order by pulling the maximum from B repeatedly.

**Chunk size selection:**
```c
if (size <= 100)  chunk_size = size / 5;   // ~√100 = 10, divided further for tuning
else              chunk_size = size / 11;  // tuned constant for n=500
```

**Phase 1 — Push chunks to B:**

```
chunk_high = chunk_size
while (a is not empty):
    scan A for elements with index < chunk_high
    for each element found:
        if element is in the lower half of the current chunk:
            pb → rb  (send to bottom of B, keep high-priority near top)
        else:
            pb        (keep near top of B)
    chunk_high += chunk_size
```

The `rb` optimization keeps larger elements within the current chunk near the top of B, reducing future rotations when pulling back.

**Phase 2 — Reconstruct A from B:**

```
while (b is not empty):
    find the position of the maximum element in B
    move it to top using rb or rrb
    pa
```

Since we always pull the maximum, A is built from largest to smallest from the bottom → smallest at top → sorted ascending.

**Complexity argument:**

- Phase 1: `n` pushes, each requiring at most `n` rotations in worst case, but on average `O(√n)` rotations per element due to chunk locality → O(n√n)
- Phase 2: `n` iterations × O(n) rotation per max-find → O(n²) worst case

In practice, phase 2 is the bottleneck. The `rb` optimization in phase 1 significantly reduces phase 2 rotation costs by pre-positioning elements near the top of B.

---

### Strategy 3 — Complex Sort — O(n log n)

**File:** `complex_sort.c`  
**Flag:** `--complex`  
**Complexity Class:** O(n log n) push_swap operations

#### Algorithm: LSD Radix Sort

Sorts by processing one bit at a time from least significant to most significant. Uses the binary representation of each element's index.

**Key insight:** After coordinate compression, all indices are in `[0, n-1]`, so we need at most `⌈log₂(n)⌉` bits.

**For each bit position (bit 0 = LSB to bit k = MSB):**

```
size = current size of A
for i in 0 .. size-1:
    if (top_of_A.index >> bit) & 1 == 1:
        ra    ← bit is 1: rotate to bottom of A
    else:
        pb    ← bit is 0: push to B

while B is not empty:
    pa        ← pull everything back
```

**Why this works:**

After processing bit 0: all even-indexed elements go to B first, then come back → A is "almost" sorted by LSB. After processing all bits: the elements are sorted by their full binary representation = sorted by index = sorted in ascending order.

This is a stable, non-comparison sort. Each pass costs exactly `2n` operations (n iterations + n `pa` calls). With `log₂(n)` passes:

```
Total = 2n × ⌈log₂(n)⌉  →  O(n log n)
```

**Bit count calculation:**
```c
static int get_max_bits(int max)
{
    int bits = 0;
    while (max >> bits)
        bits++;
    return bits;
}
```

For n = 500: max_index = 499, bits needed = 9 → 9 passes × ~1000 ops = ~9000 total. In practice significantly less due to early termination and stack state.

---

### Strategy 4 — Adaptive Sort

**File:** `adaptive_sort.c`  
**Flag:** `--adaptive` (default when no flag given)  
**Complexity Class:** Varies by disorder regime

#### Design Rationale

No single algorithm is optimal across all disorder levels. A nearly-sorted stack wastes most of radix sort's passes. A fully random stack overwhelms simple sort. The adaptive strategy measures disorder first, then dispatches to the best-fit algorithm.

#### Threshold Definitions

| Disorder Range | Regime | Strategy Dispatched | Complexity |
|----------------|--------|---------------------|------------|
| `< 0.2` | Low | Insertion-style scan with targeted swaps | O(n) |
| `0.2 ≤ d < 0.5` | Medium | Chunk sort | O(n√n) |
| `≥ 0.5` | High | LSD Radix sort | O(n log n) |

#### Threshold Justification

- **0.2 boundary:** At disorder < 0.2, fewer than 20% of pairs are inverted. The stack is mostly sorted — a linear scan with targeted corrections handles it in O(n) ops without touching B.
- **0.5 boundary:** At disorder ≥ 0.5, more than half of all pairs are misordered. The input is close to random. Chunk sort starts degrading here; radix sort's predictable O(n log n) is more reliable.
- **0.2–0.5 zone:** Partially sorted. Chunk sort's locality exploitation (elements clustering near their destination) provides its maximum advantage here.

#### Low Disorder Path — O(n)

When disorder < 0.2, the stack has few inversions. Strategy:

```
scan A from top to bottom
for each adjacent pair (top, next):
    if top > next:
        sa  ← correct the inversion
    else:
        ra  ← advance the window
```

This is a single-pass bubble-like correction. With few inversions, the number of `sa` operations is proportional to the inversion count (bounded by O(n) when disorder is low), and the number of `ra` operations is at most n. Total: O(n).

---

## Complexity Summary

| Strategy | Flag | Complexity | Best For |
|----------|------|-----------|----------|
| Simple Sort | `--simple` | O(n²) | n ≤ 5, baseline reference |
| Chunk Sort | `--medium` | O(n√n) | n ≤ 100, partial disorder |
| Radix Sort | `--complex` | O(n log n) | n = 500, high disorder |
| Adaptive | `--adaptive` | O(n) / O(n√n) / O(n log n) | Default — all cases |

---

## Resources

### Algorithm References

- Knuth, D. E. — *The Art of Computer Programming, Vol. 3: Sorting and Searching*
- [Radix Sort — Wikipedia](https://en.wikipedia.org/wiki/Radix_sort)
- [Push_swap visualizer](https://github.com/o-reo/push_swap_visualizer) — visualize your operation sequence
- [42 push_swap checker tool](https://github.com/42School/push_swap_tester) — automated correctness testing
- Big-O Cheat Sheet — https://www.bigocheatsheet.com

### AI Usage

AI was used in this project for the following tasks:

- **Conceptual clarification:** Understanding the theoretical basis of LSD radix sort applied to a stack model, and how coordinate compression enables index-based bit operations.
- **Debugging assistance:** Identifying edge cases in the `sort_three` decision tree and verifying the correctness of the `move_to_top` direction logic (ra vs rra).
- **README drafting:** Structuring the algorithm explanations and complexity arguments in this document.

All generated content was reviewed, tested against the checker, and fully understood before inclusion. AI was not used to produce any submitted source code directly.
