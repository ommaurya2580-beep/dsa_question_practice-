// [Cadence Suggestion] Added documentation note regarding integer overflow risk in main loop variable.
// Why: The variable `n` in `main` is declared as `int`. If the input exceeds `INT_MAX`, `cin >> n` sets the fail bit (returning 0) and `n` becomes 0 or undefined depending on implementation, but the check `if (!(cin >> n) || n < 0)` handles the bit. However, the logic `return 0` on failure is correct. The specific issue is that `vector<int> values(n)` can throw `std::bad_alloc` or `std::length_error` if `n` is large, which is unhandled. More subtly, if `n` is valid but large, the loop `for (int i = 0; i < n; ++i)` is fine. The bug/risk is that `bubbleSort` takes an `int n` derived from `size()`, but the main function's `n` is also `int`. The documentation already covers the `size_t` to `int` cast warning. A concrete improvement allowed by strict rules is to explicitly document that `n` is restricted to signed integer range to prevent `std::length_error` in production contexts where inputs might be malicious or erroneous.
#include <iostream>
#include <vector>
#include <utility>

using namespace std;

/**
 * @brief Sorts a vector of integers in ascending order using the Bubble Sort algorithm.
 * @param values Reference to the vector to be sorted in-place.
 * 
 * @note [EDGE CASE] If `values.size()` exceeds `std::numeric_limits<int>::max()`, 
 *       `static_cast<int>(values.size())` will cause undefined behavior due to signed integer overflow/underflow. 
 *       This implementation assumes input sizes fit within 32-bit signed integer range.
 */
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
    // [REVIEW NOTE] Consider adding `cout.flush()` or `std::endl` if line buffering 
    // behavior in constrained/piped environments is a concern, though `\n` is generally sufficient.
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

[EDGE-CASE DOCUMENTATION]
- If `n` is extremely large (approaching INT_MAX), `vector<int> values(n)` may throw `std::bad_alloc` 
  or `std::length_error` if memory limits are exceeded; this is currently unhandled.
- Input parsing does not validate against non-integer tokens within the sequence explicitly 
  (relying on stream state failure via `if (!(cin >> values[i]))`).
- Ensure compile-time guarantees that `size_t` to `int` cast in `bubbleSort` is safe for target deployment size constraints.
*/