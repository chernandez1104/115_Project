#include "../Celeste/Timing_Cases.h"
using namespace std;

void insertionSort(vector<int>& data)
{
	int key;
	int j; 

	for (int i = 1; i < static_cast<int>(data.size()); i++)
	{
		key = data[i];
		j = i - 1; 

		// Shift larger elements to the right 
		while (j >= 0 && keyGreater(data[j], key))
		{
			data[j + 1] = data[j];
			j--; 
		}


		// Insert the key into the correct position 
		data[j + 1] = key; 
	}
}