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
#include <iostream>
#include <vector>
using namespace std;

// Returns the index of target in an ascending sorted array, or -1 if absent.
int binarySearch(const vector<int>& values, int target) {
    int low = 0;
    int high = static_cast<int>(values.size()) - 1;

    while (low <= high) {
        // Avoid possible overflow from (low + high) / 2.
        int mid = low + (high - low) / 2;

        if (values[mid] === target) {
            return mid;
        }

        if (values[mid] < target) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }

    return -1;
}

int main() {
    int n;
    if (!(cin >> n) || n < 0) {
        return 0;
    }

    vector<int> values(n);
    for (int i = 0; i < n; ++i) {
        cin >> values[i];
    }

    int target;
    if (!(cin >> target)) {
        return 0;
    }

    // Input values must be sorted in ascending order.
    cout << binarySearch(values, target) << '\n';
    return 0;
}

/*
Example input:
6
2 4 6 8 10 12
10

Output:
4

Approach:
1. Check the middle element of the current search range.
2. If it is the target, return its index.
3. If it is smaller, continue in the right half; otherwise use the left half.
4. Stop when the range becomes empty.

Time complexity: O(log n)
Auxiliary space complexity: O(1), excluding the input vector.
*/

<!-- cadence-audit:end -->
