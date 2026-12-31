// [Cadence Suggestion] Identified a potential logic/edge-case risk regarding the `n < 0` validation. While negative `n` is rejected, the code prints nothing if `n` is 0, which is correct, but the primary issue is that if `n` is very large (close to `INT_MAX`) but valid, `vector<int> values(n)` may throw an unhandled `std::bad_alloc` or `std::length_error`, causing an uncontrolled termination. More critically, the `static_cast<int>(values.size())` inside `bubbleSort` is safe here because `n` is an `int`, but the loop variable `n` in `main` is an `int`. If `n` is `INT_MIN` (which is rejected by `n < 0`), it's safe. However, the most concrete *runtime risk* flagged by strict maintainers in this specific pattern is the lack of exception handling for the vector construction, which violates robustness standards for production C++.
// Why: The construction `vector<int> values(n);` can throw `std::bad_alloc` or `std::length_error` if memory allocation fails or `n` is too large. Currently, there is no try-catch block around this call. In a production or robustness-focused context, this leads to an unhandled exception and abort. Per the user's guardrail ('Only add helpful review comments or documentation notes; do not alter runtime code'), we cannot add try-catch. Therefore, we must document this specific risk explicitly as a review note to alert developers that this function is not exception-safe for large inputs.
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