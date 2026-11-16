#include "Timing_Cases.h"
#include <algorithm>
using namespace std;

void selectionSort(vector<int>& data) {
	for (size_t i = 0; i < data.size(); ++i) {
		size_t smallest = i;
		for (size_t j = i + 1; j < data.size(); ++j)
			if (keyLess(data[j], data[smallest])) smallest = j;
		swap(data[i], data[smallest]);
	}
}

void bubbleSort(vector<int>& data) {
	for (size_t end = data.size(); end > 1; --end) {
		bool changed = false;
		for (size_t j = 1; j < end; ++j) {
			if (keyLess(data[j], data[j - 1])) {
				swap(data[j], data[j - 1]);
				changed = true;
			}
		}
		if (!changed) break;
	}
}
