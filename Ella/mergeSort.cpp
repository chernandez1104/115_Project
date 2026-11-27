#include "Timing_Cases.h"

// Merges data[left..mid] and data[mid + 1..right]
static void merge(std::vector<int>& data, int left, int mid, int right) {
    std::vector<int> L(data.begin() + left, data.begin() + mid + 1);
    std::vector<int> R(data.begin() + mid + 1, data.begin() + right + 1);
    int i = 0;
    int j = 0;
    int k = left;
    // Merge into data[left..right]
    while (i < L.size() && j < R.size()) {
        // Compare
        if (keyLessEqual(L[i], R[j])) {
            data[k] = L[i];
            i++;
        } 
        else {
            data[k] = R[j];
            j++;
        }
        k++;
    }
    // Copy L[] elements
    while (i < L.size()) {
        data[k] = L[i];
        i++;
        k++;
    }
    // Copy R[] elements
    while (j < R.size()) {
        data[k] = R[j];
        j++;
        k++;
    }
}

// Start left, end right
void mergeSort(std::vector<int>& data, int left, int right) {
    if (left >= right) { return; }
    int mid = left + (right - left) / 2;
    mergeSort(data, left, mid);
    mergeSort(data, mid + 1, right);
    merge(data, left, mid, right);
}
