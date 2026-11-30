#include <vector>
#include <algorithm>
#include "Timing_Cases.h"

using namespace std;

// Sort the values by one digit using stable counting sort.
vector<int> digitCountingPass(const vector<int>& a, int base, long long exp) {
    vector<long long> counts(base, 0);
    vector<int> result(a.size());

    // Count occurrences of each digit.
    for (int x : a) {
        int digit = (x / exp) % base;
        counts[digit]++;
    }

    // Convert frequencies into cumulative counts.
    for (int i = 1; i < base; i++) {
        counts[i] += counts[i - 1];
    }

    // Place values from right to left to keep the pass stable.
    for (int i = static_cast<int>(a.size()) - 1; i >= 0; i--) {
        int digit = (a[i] / exp) % base;

        counts[digit]--;
        result[counts[digit]] = a[i];
    }

    return result;
}

// Sort nonnegative integers one digit at a time.
vector<int> radixSort(vector<int> a, int base) {
    if (a.empty()) {
        return a;
    }

    int biggest = *max_element(a.begin(), a.end());

    // Sort by the ones digit, then tens, hundreds, and so on.
    for (long long exp = 1; exp <= biggest; exp *= base) {
        a = digitCountingPass(a, base, exp);
    }

    return a;
}
