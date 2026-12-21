// [Cadence Suggestion] Added documentation regarding integer overflow risks in `low = mid + 1` and empty buffer handling.
// Why: The calculation `low = mid + 1` can theoretically cause signed integer overflow if the array size is extremely large (around 2^31-1 elements, causing mid to approach INT_MAX). Additionally, if `n` is 0, the loop `for (int i = 0; i < n; ++i)` is safe, but `high = static_cast<int>(values.size()) - 1` results in -1, which is handled correctly by the `while (low <= high)` condition. However, the behavior with extreme values or negative `n` (though checked, valid integer overflow in input constraint) should be noted for maintainers to ensure bounds are safe for production-scale memory limits.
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

        if (values[mid] == target) {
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
