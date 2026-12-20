*This project has been created as part of the 42 curriculum by mde-alme, damuniz.*
 
# push_swap
 
## Description
 
`push_swap` sorts a stack of integers using only two stacks (`a` and `b`) and a fixed set of eleven operations, and prints the shortest sequence of operations it can find.
 
The goal of the project is to experience algorithmic complexity in a concrete way. Complexity is measured in **number of push_swap operations emitted**. The program therefore embeds four strategies, one per complexity class, plus a dispatcher that chooses between them based on how disordered the input is:
 
| Strategy | Flag | Method | Class (in operations) |
|---|---|---|---|
| Simple | `--simple` | selection sort | O(n²) |
| Medium | `--medium` | chunk sort (about √n chunks) | O(n√n) |
| Complex | `--complex` | LSD binary radix sort on ranks | O(n log n) |
| Adaptive | `--adaptive` (default) | picks one of the above from the measured disorder | see below |
 
The operations are `sa sb ss pa pb ra rb rr rra rrb rrr`, as defined in the subject.
 
## Instructions
 
### Compilation
 
```
make          # builds ./push_swap  (cc -Wall -Wextra -Werror)
make clean    # removes object files
make fclean   # removes objects and the binary
make re       # fclean + all (build from scratch)
```
 
### Usage
 
```
./push_swap [--simple | --medium | --complex | --adaptive] [--bench] <integers...>
```
 
- The first integer is the top of stack `a`.
- With no strategy flag, `--adaptive` is used.
- With no integers, nothing is printed.
- The operations are written to **stdout**, one per line.
- Any error (non-integer, value outside the `int` range, duplicate, unknown flag) prints `Error` followed by a newline on **stderr**.
- `--bench` prints statistics to **stderr** after sorting: the computed disorder (percentage, two decimals), the strategy used and its complexity class, the total number of operations, and the count of each of the eleven operations. The operations on stdout are unaffected.
 
## Technical choices
 
- **Stacks** are circular doubly linked lists. All eleven operations are O(1) pointer manipulations built from four primitives (`pop_top`, `pop_bottom`, `add_top`, `add_bottom`). Because the list is circular, no pointer is NULL in a non-empty stack.
- **Ranks.** After parsing, each value is replaced (in the `rank` field) by its position in the sorted order, 0 to n-1. The rank of a value is the number of smaller values, so no sorting is needed to compute it. All strategies work on ranks, rather than on values.
- **Single entry point for operations.** Strategies only call `perform_op(state, op)`, which applies the operation to the stacks and appends it to an operation log (a doubly linked list). Nothing is printed while sorting; the log is flushed to stdout at the end. This guarantees that the output is exactly what was applied, and lets `--bench` count operations from the log.
- **Disorder** is the fraction of inverted pairs: `mistakes / total_pairs`, where a pair `(i, j)`, `i < j`, is a mistake if `a[i] > a[j]`. It is computed once, before any move.
- **Memory.** A single clean-up function releases both stacks and the operation log; every error path and every `exit` goes through it.
 
## Algorithms
 
Throughout, `n` is the number of elements and complexity is counted in emitted operations.
 
### Simple: selection sort, O(n²)
 
1. While `a` is not sorted: the next target is rank `b.size` (ranks reach `b` in increasing order, so `b` always holds ranks 0 to m-1 with m-1 on top). Rotate `a` the shorter way (`ra` or `rra`) until the target is on top, then `pb`.
2. `pa` everything back. Each `pa` places a smaller rank on top, so `a` ends up ascending.
 
**Complexity.** When `a` has `j` elements, bringing the target to the top costs at most ⌊j/2⌋ rotations (shorter direction is picked), plus one `pb`. Summing over `j = n … 1` gives at most ⌊n²/4⌋ + n, and the `pa` phase adds at most `n`. Total at most **⌊n²/4⌋ + 2n = O(n²)**.
**Space:** O(n) for the nodes.
 
### Medium: chunk sort, O(n√n)
 
Ranks are divided into `≈ √n` consecutive chunks of size `⌈n/√n⌉`.
 
1. **a → b.** For each chunk, from the lowest chunk and repeating until all its elements are pushed: if the top of `a` belongs to the chunk, `pb`; otherwise `ra`.
2. **b → a.** `a` is now empty and `b` holds ranks 0 to n-1, with the largest rank always in the top chunk. The largest rank in `b` is also always `b.size - 1`. Rotate `b` the shorter way until the largest rank is on top, then `pa`. Repeat until `b` is empty.
 
**Complexity.**
- *Phase 1:* each chunk is one sweep over what remains of `a`: a rotated element goes to the bottom behind all unexamined ones, so nothing is examined twice. Chunk `i` costs at most `n - i·⌈n/√n⌉`, so phase 1 costs at most `√n·n`.
- *Phase 2:* rotating never changes the cyclic order of `b`. Phase 1 pushes chunks one after another, so in cyclic order each chunk is a contiguous block of at most `⌈n/√n⌉` elements, with the blocks in decreasing order. The current maximum is always in the highest non-empty block, hence within `⌈n/√n⌉` positions of the top (in one direction or the other). Each extraction costs at most `⌈n/√n⌉ + 1`, so phase 2 costs at most `n(⌈n/√n⌉ + 1)`.
- *Total:* with the number of chunks and each chunk size both about √n, **O(n√n)**.
**Space:** O(n) for the nodes.
 
### Complex: LSD binary radix sort, O(n log n)
 
Ranks are 0 to n-1, so they fit in `B = ⌈log₂ n⌉` bits (largest rank nr of bits). For each bit from the least significant:
 
1. Repeat `size` times (the size of `a` at the start of the pass): if the bit of the top rank is 0, `pb`; otherwise `ra`.
2. `pa` until `b` is empty.
 
Each pass is a **stable partition** (zeros first, ones after, both groups in their original order): the rotated elements keep their order, and the elements pushed to `b` are reversed once when pushed and once more when pulled back. After the pass for bit `k`, the stack is sorted by the lowest `k + 1` bits, so after the last bit it is sorted.
 
**Complexity.** Each pass costs `n` operations in the scan plus at most `n` for the `pa`s, so at most `2n`. With ⌈log₂ n⌉ passes the total is at most **2n⌈log₂ n⌉ = O(n log n)**. 
**Space:** O(n) for the nodes.
 
### Adaptive: choosing a method from the disorder
 
The strategy measures the disorder before any move and dispatches:
 
| Disorder | Method | Class |
|---|---|---|
| < 0.2 (low) | selection sort | O(n²) |
| 0.2 ≤ d < 0.5 (medium) | chunk sort | O(n√n) |
| ≥ 0.5 (high) | radix sort | O(n log n) |
 
**Rationale for the thresholds.** Disorder is the fraction of inverted pairs, so a sorted list has 0, a reversed one has 1, and a uniformly random one averages 0.5. Below 0.2 the list is mostly in order, and the cheap-to-write quadratic method with its early stop is appropriate. Around the middle, the √n-chunk method is the compromise. A random list sits right on the 0.5 boundary, so random inputs are split between the medium and high regimes; both therefore have to meet the performance targets.
 
**Complexity.** The cost of the adaptive strategy in each regime is the cost of the method it calls, so its worst case is O(n²) for low disorder, O(n√n) for medium and O(n log n) for high disorder, matching the targets. Computing the disorder emits no operation, so it does not affect the complexity in the push_swap model. 
**Space:** O(n) for the nodes and O(1) for the dispatcher.
 
**Small inputs.** For `n ≤ 5` (and after the already-sorted check) the adaptive strategy uses a dedicated routine, since the general algorithms waste operations on tiny stacks:
 
- `n = 2`: `sa` if needed.
- `n = 3`: if the top is the maximum, `ra`; else if the middle is the maximum, `rra`; then `sa` if the top two are in the wrong order.
- `n = 4, 5`: push the smallest ranks to `b` (shorter rotation, then `pb`) until three elements remain in `a`, sort those three, then `pa` back.
 
The three comparisons use the actual ranks (not fixed values), so the 3-element routine works for any three ranks. Forced strategy flags (`--simple`, `--medium`, `--complex`) always run the algorithm they name.

**Note.** For a constant number of elements, every complexity class is the same, because complexity classes describe how the number of operations grow as `n` grows. `sort_small` never needs more than a fixed size of operations, however the 5 numbers are arranged, so its cost is bounded by a constant, which is O(1), which fits under any of the classes.

 
## Contributions
 
| Learner | Contributions |
|---|---|
| mde-alme | [TODO] |
| damuniz | [TODO] |
 
## Resources
 
**References**
 
- 42 push_swap subject
- https://www.geeksforgeeks.org/
- Wikipedia, [Selection sort](https://en.wikipedia.org/wiki/Selection_sort).
- Wikipedia, [Radix sort](https://en.wikipedia.org/wiki/Radix_sort).
- Wikipedia, [Inversion (discrete mathematics)](https://en.wikipedia.org/wiki/Inversion_(discrete_mathematics)): the disorder metric is a normalized inversion count.
- Wikipedia, [Big O notation](https://en.wikipedia.org/wiki/Big_O_notation).
- Wikipedia, [Doubly linked list](https://en.wikipedia.org/wiki/Doubly_linked_list).
 
**Use of AI**
 
AI awas used mainly for:
 
- Assistance in project management topics (work distribution and timeline planning and adherance);
- Clarifications on concepts regarding candidate algorithms comparisons (for each complexity class);
- Assistance in planning edge cases and tests;
- Drafting the structure of this README, which we then reviewed and corrected.
 