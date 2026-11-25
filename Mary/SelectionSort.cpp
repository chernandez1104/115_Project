#include "../Celeste/Timing_Cases.h"

using namespace std;

void selectionSort(vector<int>& data)
{
	int minIndex;
	int temp;
	int n = static_cast<int> (data.size());

	// Move through the unsorted array portion of the vector 
	for (int i = 0; i < n - 1; i++)
	{
		minIndex = i;

		// Find the smallest element in the unsorted portion 
		for (int j = i + 1; j < n; j++)
		{
			if (keyLess(data[j], data[minIndex]))
			{
				minIndex = j;
			}
		}

		// Swap the smallest element into its correct position 
		if (minIndex != i)
		{
			temp = data[i];
			data[i] = data[minIndex];
			data[minIndex] = temp;
		}
	}
}