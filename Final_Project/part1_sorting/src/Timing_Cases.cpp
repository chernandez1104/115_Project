#include "Timing_Cases.h"
#include "HeapSortHeader.h"
#include <algorithm>
#include <chrono>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

using Count = uint64_t;

uint64_t* comparisonCounter = nullptr;

void run(int algorithm, vector<int>& data, Count* comparisons) {
	// Enable comparison counting when comparisons is not nullptr.
	comparisonCounter = comparisons;
	switch (algorithm) {
		case 0:
			//runs Insertion sort
			insertionSort(data);
			break;
		case 1:
			//runs Selection sort
			selectionSort(data);
			break;
		case 2:
			//runs bubble sort
			bubbleSort(data);
			break;
		case 3:
			//runs buble sort
			if (!data.empty()) {
				mergeSort(data, 0, static_cast<int>(data.size()) - 1);
			}
			break;
		case 4:
			// Median-of-three quicksort
			QuickSort(data);
			break;

		case 5: {
				//runs HeapSort
				Heap myheap;
				myheap.ascendingHeapSort(data.data(),static_cast<int>(data.size()));
				break;
			}
		case 6:
			//runs counting sort
			data = CS(data, static_cast<int>(data.size()) - 1);
			break;
		case 7:
			//runs radix sort
			data = RS(data, 10, Placement::reverseTravel).val;
			break;
		default:
			//resets golbal pointer
			comparisonCounter = nullptr;
			throw invalid_argument("Invalid algorithm number");
	}
	comparisonCounter = nullptr;
}

int main(int argc, char* argv[]) {
	try {
		// Default input sizes.
		vector<int> sizes = {
			100, 250, 500, 1000, 2000, 5000, 10000
		};

		// If sizes are provided on the command line, use those instead.
		if (argc > 1) {
			sizes.clear();
			for (int i = 1; i < argc; ++i) {
				int n = stoi(argv[i]);
				if (n < 2 || n > 1000000) {
					throw invalid_argument(
							"Sizes must be between 2 and 1000000"
							);
				}
				sizes.push_back(n);
			}
		}
		const int repetitions = 100;
		const vector<string> names = {"Insertion", "Selection", "Bubble", "Merge", "Quick median-of-three", "Heap", "Counting", "Radix"};
		const vector<string> cases = {"best", "average", "worst"};
		ofstream csv("sorting_results.csv");
		if (!csv) {
			throw runtime_error("Could not open sorting_results.csv");
		}
		csv << "input_size,case,input_type,algorithm,repetitions," << "average_time_microseconds,average_key_comparisons," << "time_per_comparison_microseconds\n";
		csv << fixed << setprecision(6);
		for (int n : sizes) {
			// Sorted input: 0, 1, 2, ..., n-1.
			vector<int> sorted(n);
			iota(sorted.begin(), sorted.end(), 0);
			// Reverse-sorted input.
			vector<int> backwards = sorted;
			reverse(backwards.begin(), backwards.end());
			// An all-zero array is allowed because 0 is in [0, n-1].
			vector<int> allEqual(n, 0);
			// The correct output for the all-zero input.
			vector<int> sortedEqual = allEqual;
			// Create 100 different random permutations.
			// The fixed seed makes them reproducible.
			mt19937 generator(115u + static_cast<unsigned>(n));
			vector<vector<int>> randomInputs;
			randomInputs.reserve(repetitions);
			for (int trial = 0; trial < repetitions; ++trial) {
				vector<int> random = sorted;
				shuffle(random.begin(), random.end(), generator);
				randomInputs.push_back(random);
			}
			// Go through each algorithm.
			for (int alg = 0; alg < static_cast<int>(names.size()); ++alg) {
				// Go through best, average, and worst tests.
				for (int condition = 0; condition < static_cast<int>(cases.size()); ++condition) {
					string inputType;
					// For best and worst tests, choose the input
					// for this algorithm.
					const vector<int>* fixedInput = nullptr;
					const vector<int>* expectedOutput = nullptr;
					if (condition == 0) {
						// Best-case input.
						if (alg == 5 || alg == 7) {
							// All-equal input for heapsort and radix sort.
							fixedInput = &allEqual;
							expectedOutput = &sortedEqual;
							inputType = "all_equal";
						} else {
							fixedInput = &sorted;
							expectedOutput = &sorted;
							if (alg == 1 || alg == 6) {
								inputType = "sorted_order_independent";
							} else if (alg == 3) {
								inputType = "sorted_representative";
							} else if (alg == 4) {
								inputType = "sorted_candidate";
							} else {
								inputType = "sorted";
							}
						}
					} else if (condition == 1) {
						// Average case uses the same 100 random arrays
						// for every algorithm.
						inputType = "random_permutations";
					} else {
						// Worst-case input.
						if (alg == 4) {
							// All-equal values cause unbalanced partitions
							// in the two-way quicksort discussed in class.
							fixedInput = &allEqual;
							expectedOutput = &sortedEqual;
							inputType = "all_equal";
						} else {
							fixedInput = &backwards;
							expectedOutput = &sorted;
							if (alg == 1 || alg == 6) {
								inputType = "reverse_order_independent";
							} else if (alg == 3 || alg == 5) {
								inputType = "reverse_representative";
							} else {
								inputType = "reverse";
							}
						}
					}
					double totalTime = 0.0;
					long double totalComparisons = 0.0;
					for (int trial = 0; trial < repetitions; ++trial) {
						const vector<int>* input;
						const vector<int>* expected;
						if (condition == 1) {
							// Use a different random array each trial.
							input = &randomInputs[trial];
							expected = &sorted;
						} else {
							// Repeat the selected best/worst input.
							input = fixedInput;
							expected = expectedOutput;
						}
						// Make a fresh copy before starting the timer.
						vector<int> data = *input;
						auto start = chrono::steady_clock::now();
						run(alg, data, nullptr);
						auto finish = chrono::steady_clock::now();
						totalTime += chrono::duration<double, micro>(finish - start).count();
						// Check the entire output, not just its order.
						if (data != *expected) {
							throw runtime_error(names[alg] + " produced an incorrect result");
						}
						// Count comparisons in a separate, untimed run.
						// Cases 0-5 are comparison-based sorts.
						if (alg < 6) {
							vector<int> comparisonData = *input;
							Count comparisons = 0;
							run(alg, comparisonData, &comparisons);
							if (comparisonData != *expected) {
								throw runtime_error(names[alg] + " comparison run produced an incorrect result");
							}
							totalComparisons += comparisons;
						}
					}
					double averageTime = totalTime / repetitions;
					long double averageComparisons = totalComparisons / repetitions;
					csv << n << ',' << cases[condition] << ',' << inputType << ',' << names[alg] << ',' << repetitions << ',' << averageTime << ',';
					if (alg < 6) {
						csv << averageComparisons << ',';
						if (averageComparisons > 0) {
							csv << averageTime / averageComparisons;
						}
					} else {
						// Counting and radix sort do not have
						// key-comparison values.
						csv << ',';
					}
					csv << '\n';
					cout << "Finished n=" << n << " " << names[alg] << " " << cases[condition] << " (" << inputType << ")" << endl;
				}
			}
		}
		if (!csv) {
			throw runtime_error("Could not write results");
		}
		cout << "Saved sorting_results.csv" << endl;
	} catch (const exception& e) {
		cerr << "Error: " << e.what() << endl;
		return 1;
	}
	return 0;
}
