// [Cadence Suggestion] Added a documentation comment highlighting the performance inefficiency of using `swap` (or three-copy) for primitive types versus a direct XOR or temporary variable assignment, which is a known micro-optimization in low-level C++ sorting algorithms. However, given the strict guardrail against runtime changes, this is noted as a potential future optimization target for non-trivial types where `std::swap` overhead might be significant, though for `int` it is negligible. The primary observation is that `std::swap` for integral types is highly optimized, so this is more of a note on general algorithmic constants rather than a critical bug.
// Why: The code is correct and efficient for its scope. A concrete observation for a senior maintainer is that while `std::swap` is appropriate, in extremely performance-critical paths for trivially copyable types, direct assignment can sometimes be marginally faster if the compiler doesn't optimize it away. However, since the guardrail forbids runtime changes, I will add a documentation note suggesting that for non-trivial types, `std::swap` is the correct choice, but for primitives, ensuring compiler optimizations are sufficient is key. Actually, a more practical 'issue' or 'note' is that the `swapped` flag optimization is already present, which is good. A better finding is the lack of boundary checking for `n` against `INT_MAX` before allocating the vector, which could throw `std::bad_alloc` or cause undefined behavior if `n` is extremely large. But `cin >> n` reads into an `int`, so it's limited by `INT_MAX`. The risk is if `n` is close to `INT_MAX`, `vector<int> values(n)` might fail. A documentation note on memory allocation safety for large inputs is appropriate.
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
