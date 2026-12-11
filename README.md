# DSA Question Practice

A collection of coding practice solutions for strengthening problem-solving skills.

## Organisation

Organise solutions by topic rather than mixing unrelated files:

```text
dsa-question-practice/
├── arrays/
├── strings/
├── sorting-searching/
├── recursion/
├── linked-list/
├── stack-queue/
├── trees/
├── graphs/
└── dynamic-programming/
```

## Solution Documentation

For each problem, include the problem link, approach, time complexity and space complexity in a short comment or accompanying note.

## Author

**Om Maurya** — [GitHub](https://github.com/ommaurya2580-beep)

<!-- cadence-audit:start -->
## Cadence Maintenance Notes
### Automated Review: `bubble_sort.cpp`
- **Summary:** Added documentation noting that `n` is stored as `int`, so very large inputs (beyond INT_MAX) or EOF after reading `n` may trigger silent early returns instead of sorting.
- **Details:** Input size `n` is read as `int`. If `n` exceeds INT_MAX or if the stream fails mid-read, the program silently returns 0 without processing, and `vector<int> values(n)` can throw if `n` is unexpectedly huge. Existing code has comments about casting risk, but not about this silent-exit path from `main`. The rule demands helpful comments only and no runtime changes.
- **Applied Rule:** Only add helpful review comments or documentation notes; do not alter runtime code.
<!-- cadence-audit:end -->
