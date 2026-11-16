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
	switch (algorithm) {
		case 0: insertionSort(data); break;
		case 1: selectionSort(data); break;
		case 2: bubbleSort(data); break;
		case 3: if (!data.empty()) mergeSort(data, 0, static_cast<int>(data.size()) - 1); break;
		case 4: case 5: case 6: { mt19937 generator(115); pivotchoice choice = algorithm == 4 ? pivotchoice::First : algorithm == 5 ? pivotchoice::Random : pivotchoice::MediumofThree; QS(data, choice, generator, false); break; }
		case 7: { Heap myheap; myheap.ascendingHeapSort(data.data(), static_cast<int>(data.size())); break; }
		case 8: data = CS(data, static_cast<int>(data.size()) - 1); break;
		case 9: data = RS(data, 10, Placement::reverseTravel).val; break;
	}
	comparisonCounter = nullptr;
}
int main(int argc, char* argv[]) {
	try {
		vector<int> sizes = {100, 250, 500, 1000, 2000};
		if (argc > 1) { sizes.clear(); for (int i=1;i<argc;++i) { int n=stoi(argv[i]); if (n<2 || n>1000000) throw invalid_argument("Sizes must be between 2 and 1000000"); sizes.push_back(n); } }
		const int repetitions=100;
		const vector<string> names={"Insertion","Selection","Bubble","Merge","Quick first","Quick random","Quick median-of-three","Heap","Counting","Radix"};
		ofstream csv("sorting_results.csv");
		if (!csv) throw runtime_error("Could not open sorting_results.csv");
		csv << "input_size,input_order,algorithm,repetitions,average_time_microseconds,key_comparisons,time_per_comparison_microseconds\n" << fixed << setprecision(6);
		for (int n:sizes) {
			vector<int> sorted(n); iota(sorted.begin(),sorted.end(),0);
			vector<int> random=sorted; mt19937 generator(115u + static_cast<unsigned>(n)); shuffle(random.begin(),random.end(),generator);
			vector<int> backwards=sorted; reverse(backwards.begin(),backwards.end());
			vector<vector<int>> inputs={sorted,random,backwards};
			vector<string> orders={"sorted","random","reverse"};
			for (size_t condition=0;condition<inputs.size();++condition) {
				for (int alg=0;alg<static_cast<int>(names.size());++alg) {
					double total=0;
					for (int trial=0;trial<repetitions;++trial) {
						vector<int> data=inputs[condition];
						auto start=chrono::steady_clock::now(); run(alg,data,nullptr); auto finish=chrono::steady_clock::now();
						total+=chrono::duration<double,micro>(finish-start).count();
						if (data!=sorted) throw runtime_error(names[alg]+" produced an incorrect result");
					}
					double average=total/repetitions; Count comparisons=0;
					if (alg<8) { vector<int> data=inputs[condition]; run(alg,data,&comparisons); if (data!=sorted) throw runtime_error("Comparison run failed"); }
					csv << n << ',' << orders[condition] << ',' << names[alg] << ',' << repetitions << ',' << average << ',';
					if (alg<8) csv << comparisons << ',' << (comparisons ? average/comparisons : 0);
					else csv << ',';
					csv << '\n';
				}
				cout << "Finished n=" << n << " " << orders[condition] << '\n';
			}
		}
		if (!csv) throw runtime_error("Could not write results");
		cout << "Saved sorting_results.csv\n";
	} catch (const exception& e) { cerr << "Error: " << e.what() << '\n'; return 1; }
}
