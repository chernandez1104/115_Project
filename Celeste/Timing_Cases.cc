#include "Timing_Cases.h"
#include "HeapSortHeader.h"
#include <algorithm>
#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <stdexcept>
#include <string>
#include <vector>
using namespace std;
using Count = uint64_t;
uint64_t* comparisonCounter = nullptr;

void run(int algorithm, vector<int>& data, Count* comparisons) {
	comparisonCounter = comparisons;
	// Point the global counter to the provided variable before sorting starts
	switch (algorithm) {
		case 0: 
			//runs insertion sort
			insertionSort(data);
		       	break;
		case 1: 
			//runs selction sort
			selectionSort(data); 
			break;
		case 2: 
			//runs bubble sort
			bubbleSort(data); 
			break;
		case 3: 
			//runs mergesort
			if (!data.empty()) 
				mergeSort(data, 0, static_cast<int>(data.size()) - 1); 
				break;
		case 4: case 5: case 6: { 
						// Initialize random number generator with a fixed seed (115) for reproducibility
						mt19937 generator(115); 
						// Map algorithm ID to the corresponding QuickSort pivot selection strategy
						pivotchoice choice = algorithm == 4 ? pivotchoice::First : algorithm == 5 ? pivotchoice::Random : pivotchoice::MediumofThree; 
						//runs quicksort
						QS(data, choice, generator, false); 
						break; 
					}
		case 7: { 
				// Instantiate Heap object and sort the underlying raw array of the vector
				Heap myheap; 
				myheap.ascendingHeapSort(data.data(), static_cast<int>(data.size())); 
				break; 
			}
		case 8: 
			// runs count sort
			data = CS(data, static_cast<int>(data.size()) - 1); 
			break;
		case 9: 
			//runs radix sort
			data = RS(data, 10, Placement::reverseTravel).val; 
			break;
	}
	//restes global pointer after sorting is complete
	comparisonCounter = nullptr;
}
int main(int argc, char* argv[]) {
	try {
		vector<int> sizes = {100, 250, 500, 1000, 2000, 5000, 10000}; //makes the defualt sizes of the input
		//if comand line arguments are given override vectors default sizes
		if (argc > 1) { 
			sizes.clear(); 
			for (int i=1;i<argc;++i) { 
				int n=stoi(argv[i]); 
				if (n<2 || n>1000000) throw invalid_argument("Sizes must be between 2 and 1000000"); 
				sizes.push_back(n); 
			} 
		}
		const int repetitions = 100; //number of times repeated
		//puts names to algorithms based on id 0-9
		const vector<string> names = {"Insertion","Selection","Bubble","Merge","Quick first","Quick random","Quick median-of-three","Heap","Counting","Radix"};
		//opens csv file and makesure it is opened corrctly
		ofstream csv("sorting_results.csv");
		if (!csv) throw runtime_error("Could not open sorting_results.csv");
		//Write the CSV column headers and set floating-point formatting to 6 decimal places
		csv << "input_size,input_order,algorithm,repetitions,average_time_microseconds,key_comparisons,time_per_comparison_microseconds" << endl << fixed << setprecision(6);
		//goes over each input size
		for (int n:sizes) {
			//creates presorted data set
			vector<int> sorted(n); 
			iota(sorted.begin(),sorted.end(),0);
			//creates random data set
			vector<int> random=sorted; 
			mt19937 generator(115u + static_cast<unsigned>(n)); 
			shuffle(random.begin(),random.end(),generator);
			//creates backwards data set
			vector<int> backwards=sorted; 
			reverse(backwards.begin(),backwards.end());
			//puts the three together so it can go through iteration
			vector<vector<int>> inputs={sorted,random,backwards};
			vector<string> orders={"sorted","random","reverse"};
			//testing the each input order
			for (size_t condition=0;condition<inputs.size();++condition) {
				//test each of the algorithms
				for (int alg=0;alg<static_cast<int>(names.size());++alg) {
					double total=0;
					//runs the timming
					for (int trial=0;trial<repetitions;++trial) {
						vector<int> data=inputs[condition];//copies unsorted vector
						auto start=chrono::steady_clock::now(); 
						run(alg,data,nullptr); 
						auto finish=chrono::steady_clock::now();
						total+=chrono::duration<double,micro>(finish-start).count();//calulates the time
						//checks if it sorted properly
						if (data!=sorted) throw runtime_error(names[alg]+" produced an incorrect result");
					}
					//calculates the average runtime across all repitions
					double average=total/repetitions; 
					Count comparisons=0;
					//Algorithms 0-7 are comparison-based; run one extra pass to count comparisons
                    			//(Algorithms 8 and 9 are Counting and Radix sort, which do not use key comparisons)
					if (alg<8) { vector<int> data=inputs[condition];
						run(alg,data,&comparisons); 
						if (data!=sorted) throw runtime_error("Comparison run failed"); 
					}
					//Write benchmark metrics for this algorithm and condition to the CSV file
					csv << n << ',' << orders[condition] << ',' << names[alg] << ',' << repetitions << ',' << average << ',';
					//Include comparison metrics only for comparison-based sorts
					if (alg<8) csv << comparisons << ',' << (comparisons ? average/comparisons : 0);
					else csv << ','; //leaves comparison collom blank if not used by algorithm
					csv << endl;
				}
				//to show progress on screen when program is runing
				cout << "Finished n=" << n << " " << orders[condition] << endl;
			}
		}
		//verifys that there was no file write error
		if (!csv) throw runtime_error("Could not write results");
		cout << "Saved sorting_results.csv" << endl;
	} catch (const exception& e) {
	        //Catch and report any validation, runtime, or file I/O errors	
		cerr << "Error: " << e.what() << endl; 
		return 1; 
	}
}
