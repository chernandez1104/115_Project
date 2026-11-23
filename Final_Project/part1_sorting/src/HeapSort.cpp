#include "Timing_Cases.h"
#include "HeapSortHeader.h"
#include <algorithm>

using namespace std;

// Make sure the subtree rooted at i follows the max-heap property.
void Heap::max_heapify(int Arr[], int i, int n) {
	int left = 2 * i + 1;
	int right = 2 * i + 2;
	int largest = i;

	if (left < n && keyGreater(Arr[left], Arr[largest])) {
		largest = left;
	}

	if (right < n && keyGreater(Arr[right], Arr[largest])) {
		largest = right;
	}

	if (largest != i) {
		swap(Arr[i], Arr[largest]);
		max_heapify(Arr, largest, n);
	}
}

// Build a max heap from the input array.
void Heap::buildMaxHeap(int Arr[], int n) {
	for (int i = n / 2 - 1; i >= 0; i--) {
		max_heapify(Arr, i, n);
	}
}

// Sort the array in ascending order.
void Heap::ascendingHeapSort(int Arr[], int n) {
	buildMaxHeap(Arr, n);

	for (int i = n - 1; i > 0; i--) {
		swap(Arr[0], Arr[i]);
		max_heapify(Arr, 0, i);
	}
}
