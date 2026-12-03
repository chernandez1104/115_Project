#include "../src/Timing_Cases.h"
#include <iostream>
#include <vector>
#include <numeric>
#include <algorithm>

using namespace std; 

// Temporary comparison counter for independant testing 
uint64_t* comparisonCounter = nullptr; 

// Display the contents of a vector 
void printData(const vector<int>& data)
{
	for (int i = 0; i < static_cast<int>(data.size()); i++)
	{
		cout << data[i] << " ";
	}

	cout << endl; 

}

int main()
{
	vector<int> original(100);

	iota(original.begin(), original.end(), 0);

	reverse(original.begin(), original.end());

	vector<int> insertionData = original;
	vector<int> selectionData = original; 

	uint64_t insertionComparisons = 0; 
	uint64_t selectionComparisons = 0;

	cout << "Original Data: ";
	printData(original);


	// Test Insertion Sort 
	comparisonCounter = nullptr;
	insertionSort(insertionData);

	cout << "\nInsertion Sort: ";
	printData(insertionData);
	cout << "Comparisons: " << insertionComparisons << endl;

	// Test Selection Sort
	comparisonCounter = nullptr; 
	selectionSort(selectionData);

	cout << "\nSelection Sort: ";
	printData(selectionData);
	cout << "Comparisons: " << selectionComparisons << endl;

	comparisonCounter = nullptr; 

	return 0; 
}
