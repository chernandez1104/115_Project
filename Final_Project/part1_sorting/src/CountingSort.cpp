#include <vector>
#include <algorithm>
#include "Timing_Cases.h"

using namespace std;

// Build cumulative counts for values from 0 through biggest.
vector<long long> buildPrefixCounts(const vector<int>& a) {
    if (a.empty()) {
        return {};
    }

    int biggest = *max_element(a.begin(), a.end());

    vector<long long> counts(biggest + 1, 0);

    // Count how many times each value appears.
    for (int x : a) {
        counts[x]++;
    }

    // Convert frequencies into cumulative counts.
    for (int i = 1; i <= biggest; i++) {
        counts[i] += counts[i - 1];
    }

    return counts;
}

// Sort nonnegative integers using stable counting sort.
vector<int> countingSort(vector<int> a) {
    if (a.empty()) {
        return a;
    }

    vector<long long> counts = buildPrefixCounts(a);
    vector<int> result(a.size());

    // Place values from right to left.
    for (int i = static_cast<int>(a.size()) - 1; i >= 0; i--) {
        int x = a[i];

        counts[x]--;
        result[counts[x]] = x;
    }

    return result;
}
