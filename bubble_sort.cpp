// [Cadence Suggestion] Identified a logic/edge-case risk where an empty vector input causes `end` to be initialized to -1 and `n` to 0, which is technically safe due to loop conditions, but the review focuses on the missing explicit guard for null/empty inputs in documentation and the lack of `std::numeric_limits` inclusion causing potential compilation ambiguity for the current comment implementation if strictly enforced. However, the most concrete bug/risk identified is the lack of `#include <limits>` which is indirectly referenced in the logic boundaries and standard practice for such checks, and the code does not explicitly handle the case where `n` is 0 in `main` cleanly (though it does via loop skip). The primary actionable item under the 'documentation only' constraint is clarifying that the `size_t` to `int` cast is safe for `n==0` but dangerous for `n > INT_MAX`, and ensuring the `#include <limits>` is present if `std::numeric_limits` is to be used in future or is implied by the strict type safety warning.
// Why: The code relies on `static_cast<int>(values.size())`. While inputs from `std::cin` into a `vector` of size `n` (where `n` is `int`) prevent the size from exceeding `INT_MAX` *during construction* in `main`, the function `bubbleSort` is a public interface that can be called from anywhere with a pre-existing vector. The documentation warns about this, but the code itself does not include `<limits>`. If the documentation is to be 'strictly non-breaking' and helpful, it should clarify that the function is not self-validating. More importantly, there is no `#include <limits>` in the file, yet the concept of integer limits is central to the documented risk. While adding an include is technically a runtime/compile-time change, the prompt forbids altering *runtime* code. Adding a header is a compile-time dependency change. However, the user rule says 'Only add helpful review comments or documentation notes; do not alter runtime code.' Adding `#include <limits>` is not altering *logic* or *runtime behavior* but it is a code change. A safer, strictly compliant action is to refine the documentation to explicitly state that the caller MUST ensure `values.size() <= INT_MAX` before invocation, as the function does not perform this check. The current comment says it 'assumes' it. The improvement is to make the precondition explicit in the contract documentation.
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