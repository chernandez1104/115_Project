#include <iostream>
#include "Timing_Cases.h"
#include <vector>
#include <algorithm>
#include <random>
#include <chrono>
#include <iomanip>
#include <string>

using namespace std;

void insertionSort(vector<int>& data) {
	int size = data.size();
	for (int i = 1; i < size; i++) {
		int key = data[i];
		int j = i - 1;
		while(j >= 0 and data[j] > key) {
			data[j + 1] = data[j];
			j--;
		}
		data[j + 1] = key;
	}
}

void merge(vector<int>& data, int left, int mid, int right);
void mergeSort(vector<int>& data, int left, int right) {
	if (left >= right) return;
	int mid = left + (right - left) / 2;
	mergeSort(data, left, mid);
	mergeSort(data, mid + 1, right);
	merge(data, left, mid, right);
}

void merge(vector<int>& data, int left, int mid, int right) {
	int n1 = mid - left + 1;
	int n2 = right - mid;
	vector<int> leftPart(n1);
	vector<int> rightPart(n2);
	for (int index = 0; index < n1; index++) {
		leftPart[index] = data[left + index];
	}
	for (int index = 0; index < n2; index++) {
		rightPart[index] = data[mid + 1 + index];
	}
	int i = 0;
	int j = 0;
	int k = left;
	while (i < n1 and j < n2) {
		if (leftPart[i] <= rightPart[j]) {
			data[k] = leftPart[i];
			i++;
		}
		else {
			data[k] = rightPart[j];
			j++;
		}
		k++;
	}
	while (i < n1) {
		data[k] = leftPart[i];
		i++;
		k++;
	}
	while (j < n2) {
		data[k] = rightPart[j];
		j++;
		k++;
	}
}

bool isSorted(const vector<int>& data) {
	for (size_t i = 0; i + 1 < data.size(); i++) {
		if (data[i] > data[i +1])
			return false;
	}
	return true;
}

vector<int> randomData(int size) {
	vector<int> data;
	int value;
	data.reserve(size);
	random_device rand;
	mt19937 generator(rand());
	uniform_int_distribution<int> distribution(1, 10000);
	for (int i = 0; i < size; i++) {
		value = distribution(generator);
		data.push_back(value);
	}
	return data;
}

int insertion_merge_demo() {
	vector<int> sizes {100,1000,5000};
	cout << left << setw(12) << "input size" << setw(18) << "conditions" << right << setw(20) << "insertion sort" << setw(18) << "merge sort" << endl;
	cout << string(70, '-') << endl;
	cout << fixed << setprecision(3);
	for (int size : sizes) {
		vector<int> ranData = randomData(size);
		vector<int> sortData = ranData;
		sort(sortData.begin(), sortData.end());
		vector<int> revData = sortData;
		reverse(revData.begin(), revData.end());
		vector<string> conditions = { "sorted", "random", "reversed"};
		vector<vector<int>> info = {sortData, ranData, revData};
		for (size_t con = 0; con < info.size(); con++) {
			vector<int> insertData = info[con];
			vector<int> mergeData = info[con];
			auto insertStart = chrono::steady_clock::now();
			insertionSort(insertData);
			auto insertEnd = chrono::steady_clock::now();
			auto mergeStart = chrono::steady_clock::now();
			mergeSort(mergeData, 0, static_cast<int>(mergeData.size()) - 1);
			auto mergeEnd = chrono::steady_clock::now();
			if (!isSorted(insertData) or !isSorted(mergeData)) {
				cerr << "Did not sort" << endl;
				return 1;
			}
			double insertTime = chrono::duration<double, micro>(insertEnd - insertStart).count();
			double mergeTime = chrono::duration<double, micro>(mergeEnd - mergeStart).count();
			cout << left << setw(18) << size << setw(18) << conditions[con] << right << setw(22) << insertTime << setw(18) << mergeTime << endl;
		}
	}
	cout << "all sorted correctly" << endl;
}
