# Sorting Algorithms Laboratory

## Objective
This lab focuses on two classic divide-and-conquer sorting strategies:

- merge sort
- quick sort

Students must implement both algorithms, compare their behavior, and reason about their asymptotic complexity.

## Required tasks
Students must implement the following operations:

- `mergeSort(values)`
- `quickSort(values)`
- helper routines for merge and partition logic
- checks for whether a vector is sorted

## Analysis expectations
### Merge sort

Merge sort splits the vector into two halves until each subvector has at most one
element, then merges the sorted halves. Merging takes linear time, and there are
logarithmically many levels of splitting, so best-, average-, and worst-case
time are all **O(n log n)**. The implementation uses **O(n)** auxiliary storage
for the merged values, in addition to **O(log n)** recursion stack space.

The merge is stable: when the next values from the two halves are equal, it
chooses the value from the left half first. Its predictable running time and
stability make merge sort a good choice when consistent performance matters,
including on already sorted, reverse-sorted, or duplicate-heavy input.

### Quick sort

Quick sort partitions values around a pivot, then recursively sorts the ranges
below and above it. Balanced partitions give best- and average-case time of
**O(n log n)**; repeatedly unbalanced partitions give **O(n²)** worst-case
time. This implementation selects a median-of-three pivot and groups values
equal to the pivot in one partition, which helps with sorted and duplicate-heavy
inputs but does not eliminate the theoretical worst case for adversarial input.
It recurses into the smaller partition first and iterates over the larger one,
keeping stack use at **O(log n)** even when partitions are unbalanced. The
partitioning is in place, so auxiliary space apart from the recursion stack is
**O(1)**.

Quick sort is often faster in practice for in-memory data because partitioning
is in place and has good cache locality. Its pivot choice affects how balanced
the partitions are: a poor pivot can lead to quadratic time, while a pivot near
the middle tends to give efficient partitions.

### Comparison

Use merge sort when stable ordering or a guaranteed **O(n log n)** runtime is
important. Use quick sort when in-place partitioning and average-case speed are
preferred and its worst-case runtime is acceptable. Both algorithms handle
duplicate values correctly; merge sort retains their relative order, while
quick sort does not promise stability.

## Important comparison points
Students should discuss:

- recursive structure and recursion depth;
- whether the algorithm is in-place or requires auxiliary storage;
- worst-case behavior on already sorted or reverse-sorted inputs;
- the role of partitioning in quick sort;
- how merge sort handles duplicates and large input sizes efficiently.
