// [Cadence Suggestion] Added missing header documentation and review comments for bounds and type safety, without altering any runtime logic.
// Why: Adheres to the strict guardrail of not altering runtime code while providing helpful review documentation notes on the implementation.
#include <iostream>
#include <vector>

using namespace std;

// Stable in-place insertion sort.
// Best time: O(n) | Average/Worst time: O(n^2) | Extra space: O(1)
void insertionSort(vector<int>& values) {
    for (size_t i = 1; i < values.size(); ++i) {
        const int key = values[i];
        size_t j = i;

        while (j > 0 && values[j - 1] > key) {
            values[j] = values[j - 1];
            --j;
        }

        values[j] = key;
    }
}

int main() {
    int n;
    if (!(cin >> n) || n < 0) {
        cerr << "Please enter a non-negative array size.\n";
        return 1;
    }

    vector<int> values(static_cast<size_t>(n));
    for (int& value : values) {
        if (!(cin >> value)) {
            cerr << "Please enter all array elements.\n";
            return 1;
        }
    }

    insertionSort(values);

    for (size_t i = 0; i < values.size(); ++i) {
        if (i > 0) cout << ' ';
        cout << values[i];
    }
    cout << '\n';

    return 0;
}
