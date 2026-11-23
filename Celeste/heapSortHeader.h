#pragma once
class Heap
{
private:
	int minHeapSize;
public:
    int Arr[1000];
    Heap();

    void printArray(int Arr[], int n);

    // Max heap
    void modifyValMax(int Arr[], int n, int i, int val);
    void insert_value_maxHeap(int Arr[], int val, int& n);
    void max_heapify(int Arr[], int i, int n);
    int extract_maximum(int Arr[], int& n);
    void ascendingHeapSort(int Arr[], int n);
    void buildMaxHeap(int Arr[], int n);

    // Min heap
    void modifyValMin(int Arr[], int n, int i, int val);
    void insert_value_minHeap(int Arr[], int val, int& n);
    void min_heapify(int Arr[], int i);
    int extract_minimum(int Arr[]);
    void descendingHeapSort(int Arr[], int n);
    void buildMinHeap(int Arr[], int n);
};
