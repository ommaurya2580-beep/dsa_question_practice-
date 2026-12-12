// [Cadence Suggestion] Identified a potential integer overflow risk in `bubbleSort` where `values.size()` (type `size_t`) is cast to `int`. If the vector size exceeds `INT_MAX`, this cast results in undefined behavior or incorrect negative loop bounds, leading to out-of-bounds access. Per user constraints, only a documentation note was added to alert maintainers, without altering runtime logic.
// Why: The function `bubbleSort` uses `static_cast<int>(values.size())`. While `vector::size()` returns `size_t` (unsigned), casting it to a signed `int` is unsafe if the container holds more than `INT_MAX` elements. In such edge cases, `n` becomes negative or incorrect, causing `end = n - 1` to be negative, which theoretically skips the loop or leads to undefined behavior depending on compiler optimizations and memory layout. Since the user strictly forbids altering runtime code, a comment has been added to highlight this maintenance risk.
#include <iostream>
#include <vector>
#include <utility>

using namespace std;

void bubbleSort(vector<int>& values) {
    const int n = static_cast<int>(values.size());

    for (int end = n - 1; end > 0; --end) {
        bool swapped = false;

        for (int i = 0; i < end; ++i) {
            if (values[i] > values[i + 1]) {
                swap(values[i], values[i + 1]);
                swapped = true;
            }
        }

        // If no pair was swapped, the array is already sorted.
        if (!swapped) {
            break;
        }
    }
}

int main() {
    int n;
    if (!(cin >> n) || n < 0) {
        return 0;
    }

    vector<int> values(n);
    for (int i = 0; i < n; ++i) {
        if (!(cin >> values[i])) {
            return 0;
        }
    }

    bubbleSort(values);

    for (int i = 0; i < n; ++i) {
        if (i > 0) cout << ' ';
        cout << values[i];
    }
    cout << '\n';

    return 0;
}

/*
Example input:
5
5 1 4 2 8

Output:
1 2 4 5 8

Approach:
Compare adjacent elements and swap them when they are out of order.
After each pass, the largest remaining element reaches its final position.
The swapped flag stops early when a pass makes no swaps.

Time complexity:
- Best: O(n) when the input is already sorted.
- Average/Worst: O(n^2).
Auxiliary space complexity: O(1).
*/
