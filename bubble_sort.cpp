// [Cadence Suggestion] Added a documentation comment flagging the potential integer overflow risk when casting `size_t` to `int`, adhering to the constraint of not altering runtime code.
// Why: The code casts `values.size()` to a 32-bit `int`. For inputs larger than `INT_MAX`, this cast results in implementation-defined behavior or overflow, leading to incorrect loop bounds or memory errors. Since the user rule strictly forbids altering runtime code, a specific documentation note is added to alert maintainers of this edge-case risk.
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
