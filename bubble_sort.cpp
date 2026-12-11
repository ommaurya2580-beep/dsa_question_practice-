// [Cadence Suggestion] Added a documentation note flagging integer overflow risk when casting `size_t` to `int`.
// Why: Casting `values.size()` (which is `size_t`) to a 32-bit `int` poses an edge-case risk for inputs exceeding `INT_MAX`. Following the strict user rule to avoid breaking changes or modifying runtime code, a documentation comment has been added to highlight this risk for future maintainers.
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
