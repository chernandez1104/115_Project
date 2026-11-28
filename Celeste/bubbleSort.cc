#include "Timing_Cases.h"

void bubbleSort(std::vector<int>& data) {
    int n = data.size();
    // Outer loop - Elements to be sorted
    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;
        // Inner loop - Shrinks by one per pass
        for (int j = 0; j < n - 1 - i; j++) {
            // Compare
            if (keyGreater(data[j], data[j + 1])) {
                std::swap(data[j], data[j + 1]);
                swapped = true;
            }
        }
        // Already sorted
        if (!swapped) { break; }
    }
}
