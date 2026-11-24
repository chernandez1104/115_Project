#include "Timing_Cases.h"
#include <vector>
#include <algorithm>

using namespace std;

// Find the index of the median of three values.
int mediumOfThree(const vector<int>& data, int a, int b, int c) {
	if ((keyLessEqual(data[a], data[b]) and  keyLessEqual(data[b], data[c])) or (keyLessEqual(data[c], data[b]) and keyLessEqual(data[b], data[a]))) {
		return b;
	}

	if ((keyLessEqual(data[b], data[a]) and keyLessEqual(data[a], data[c])) or (keyLessEqual(data[c], data[a]) and keyLessEqual(data[a], data[b]))) {
		return a;
	}

	return c;
}
// Choose the median of the first, middle, and last values.
int Piviot(const vector<int>& data, int low, int high) {
	int mid = low + (high - low) / 2;
	return mediumOfThree(data, low, mid, high);
}

int partition(vector<int>& data, int low, int high) {
	int val = data[high];
	int i = low;
	for (int j = low; j < high; ++j) {
		if (keyLess(data[j], val)) {
			swap(data[i], data[j]);
			++i;
		}
	}
	swap(data[i], data[high]);
	return i;
}

void QuickSort(vector<int>& data, int low, int high) {
	if (low >= high) {
		return;
	}
	int piviot = Piviot(data, low, high);
	swap(data[piviot], data[high]);
	int part = partition(data, low, high);
	QuickSort(data, low, part - 1);
	QuickSort(data, part + 1, high);
}

// This is the function called by Timing_Cases.cc.
void QuickSort(vector<int>& data) {
	if (!data.empty()) {
		QuickSort(data, 0, static_cast<int>(data.size()) - 1);
	}
}
