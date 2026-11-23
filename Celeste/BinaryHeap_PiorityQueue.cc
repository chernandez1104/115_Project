#include <iostream>
#include "Timing_Cases.h"
#include "HeapSortHeader.h"

using namespace std;

Heap::Heap() {
	for (int i = 0; i < 1000; i++) {
		Arr[i] = 0;
	}
}

void Heap::printArray(int Arr[], int n) {
	for (int i = 0; i < n; i++) {
		cout << Arr[i] << " ";
	}
	cout << endl;
}

void Heap::max_heapify(int Arr[], int i, int n) {
	int left = 2 * i + 1;
	int right = 2 * i + 2;
	int largest = i;
	if (left < n and Arr[left] > Arr[largest]) { largest = left; }
	if (right < n and Arr[right] > Arr[largest]) { largest = right; }
	if (largest != i) {
		swap(Arr[i], Arr[largest]);
		max_heapify(Arr, largest, n);
	}
}

void Heap::min_heapify(int Arr[], int i) {
	int left = 2 * i + 1;
	int right = 2 * i + 2;
	int smallest = i;
	if (left < minHeapSize and Arr[left] < Arr[smallest]) { smallest = left; }
	if (right < minHeapSize and Arr[right] < Arr[smallest]) { smallest = right; }
	if (smallest != i) {
		swap(Arr[i], Arr[smallest]);
		min_heapify(Arr, smallest);
	}
}

void Heap::buildMaxHeap(int Arr[], int n) {
	for (int i = n/2 - 1; i >= 0; i--) {
		max_heapify(Arr, i, n);
	}
}

void Heap::buildMinHeap(int Arr[], int n) {
	for (int i = n/2 - 1; i >= 0; i--) {
		min_heapify(Arr, i);
	}
}

void Heap::insert_value_maxHeap(int Arr[], int val, int& n) {
	Arr[n] = val;
	n++;
	int i = n - 1;
	while (i > 0 and Arr[(i- 1) / 2] < Arr[i]) {
		int parent = (i - 1) / 2;
		swap(Arr[i], Arr[parent]);
		i = parent;
	}	
}

void Heap::insert_value_minHeap(int Arr[], int val, int& n) {
	Arr[n] = val;
	n++;
	minHeapSize = n;
	int i = n - 1;
	while (i > 0 and Arr[(i - 1) / 2] > Arr[i]) {
		int parent = (i - 1) / 2;
		swap(Arr[i], Arr[parent]);
		i = parent;
	}
}

int Heap::extract_maximum(int Arr[], int& n) {
	if (n <= 0) { return -1; }
	int max = Arr[0];
	Arr[0] = n - 1;
	n--;
	max_heapify(Arr, 0, n);
	return max;
}

int Heap::extract_minimum(int Arr[]) {
	if (minHeapSize <= 0) { return -1; }
	int min = Arr[0];
	Arr[0] = Arr[minHeapSize - 1];
	minHeapSize--;
	min_heapify(Arr, 0);
	return min;
}

void Heap::modifyValMax(int Arr[], int n, int i, int val) {
	if (i < 0 and i >= n) {
		cout << "Error outside of heap range" << endl;
		return;
	}
	int old = Arr[i];
	Arr[i] = val;
	if (i > 0 and Arr[i] > Arr[(i - 1) / 2]) {
		while (i > 0 and Arr[(i - 1) / 2] < Arr[i]) {
			int parent = (i - 1) / 2;
			swap(Arr[i], Arr[parent]);
			i = parent;
		}
	}
	else if (val < old) { max_heapify(Arr, i, n); }
}

void Heap::modifyValMin(int Arr[], int n, int i, int val) {
	if (i < 0 and i >= n) {
		cout << "Error outside of heap range" << endl;
		return;
	}
	int old = Arr[i];
	Arr[i] = val;
	if (i > 0 and Arr[i] < Arr[(i - 1) / 2]) {
		while (i > 0 and Arr[(i - 1) / 2] < Arr[i]) {
			int parent = (i - 1) / 2;
			swap(Arr[i], Arr[parent]);
			i = parent;
		}	
	}
	else if (val > old) { min_heapify(Arr, i); }
}

void Heap::ascendingHeapSort(int Arr[], int n) {
	buildMaxHeap(Arr, n);
	for (int i = n - 1; i > 0; i--) {
		swap(Arr[0], Arr[i]);
		max_heapify(Arr, 0, i);
	}	
}

void Heap::descendingHeapSort(int Arr[], int n) {
	buildMinHeap(Arr, n);
	for (int i = n - 1; i > 0; i--) {
		swap(Arr[0], Arr[i]);
		minHeapSize = i;
		min_heapify(Arr, 0);
	}
	minHeapSize = n;
}

int binaryHeap_PriorityQueue_demo() {
	Heap myheap;
	int n = 0;
	int choice;
	cout << "enter 0 for acessending and 1 for decennding" << endl;
	cin >> choice;
	int elem [] = {4,3,2,6};
	int size = 4;
	myheap.printArray(elem, size);
	if (choice == 0) {
		myheap.buildMaxHeap(myheap.Arr, n);
		for (int i = 0; i < size; i++) {
			myheap.insert_value_maxHeap(myheap.Arr, elem[i], n);
		}
		cout << "intput 9" << endl;
		myheap.insert_value_maxHeap(myheap.Arr, 9, n);
		int temp[1000];
		for (int i = 0; i < n; i++) {
			temp[i] = myheap.Arr[i];
		}
		myheap.ascendingHeapSort(temp, n);
		cout << "sorted heap: " << endl;
		myheap.printArray(temp,n);
		int max = myheap.extract_maximum(myheap.Arr, n);
		cout << "extracted maximum: " << max << endl;
		for (int i = 0; i < n; i++) {
			temp[i] = myheap.Arr[i];
		}
		myheap.ascendingHeapSort(temp,n);
		cout << "sorted heap" << endl;
		myheap.printArray(temp, n);
	}
	else if (choice == 1) {
		myheap.buildMinHeap(myheap.Arr, n);
		for (int i = 0; i < size; i++) {
			myheap.insert_value_minHeap(myheap.Arr, elem[i], n);
		}
		cout << "input 9" << endl;
		myheap.insert_value_minHeap(myheap.Arr, 9, n);
		int temp[1000];
		for (int i = 0; i < n; i++) {
			temp[i] = myheap.Arr[i];
		}
		myheap.descendingHeapSort(temp, n);
		cout << "sorted heap: " << endl;
		myheap.printArray(temp, n);
		int min = myheap.extract_minimum(myheap.Arr);
		n--;
		cout << "extracted minimum: " << min << endl;
		for (int i = 0; i < n; i++) {
			temp[i] = myheap.Arr[i];
		}
		myheap.descendingHeapSort(temp,n);
		cout << "sorted heap: " << endl;
		myheap.printArray(temp, n);
	}
}
