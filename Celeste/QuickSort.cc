#include <iostream>
#include "Timing_Cases.h"
#include <vector>
#include <algorithm>
#include <random>
#include <chrono>
#include <iomanip>
#include <stdexcept>
#include <string>

using namespace std;

/*enum class pivotchoice {
	First,
	Random,
	MediumofThree
};*/

string pivotName(pivotchoice choice) {
	if (choice == pivotchoice::First) return "First";
	if (choice == pivotchoice::Random) return "Random";
	return "Medium of Three";
}

int mediumOfThree(const vector<int>& data, int a, int b, int c) {
	if ((data[a] <= data[b] && data[b] <= data[c]) || (data[c] <= data[b] && data[b] <= data[a])) return b;
	if ((data[b] <= data[a] && data[a] <= data[c]) || (data[c] <= data[a] && data[a] <= data[b])) return a;
	return c;
}

int Piviot(const vector<int>& data, int low, int high, pivotchoice choice, mt19937& rng) {
	if (choice == pivotchoice::First) { return low; }
	else if (choice == pivotchoice::Random) {
		uniform_int_distribution<int> dist(low, high);
		return dist(rng);
	}
	int mid = low + (high - low) / 2;
	return mediumOfThree(data, low, mid, high);
}

int partition(vector<int>& data, int low, int high, bool trace) {
	int val = data[high];
	int i = low;

	for (int j = low; j < high; ++j) {
		if (data[j] < val) {
			swap(data[i], data[j]);
			++i;
		}
	}

	swap(data[i], data[high]);

	if (trace) {
		cout << "  partition result: pivot " << val
			<< " is now at index " << i << " -> ";

		for (int k = low; k <= high; ++k) {
			cout << data[k] << ' ';
		}
		cout << endl;
	}

	return i;
}

void QS(vector<int>& data, int low, int high, pivotchoice choice, mt19937& rng, bool trace) {
	if (low >= high) {
		return;
	}
	int piviot = Piviot(data, low, high, choice, rng);
	int val = data[piviot];
	swap(data[piviot], data[high]);
	if (trace) {
		cout << "range: " << low << ", " << high << " chose " << pivotName(choice) << "piviot " << val << " index: " << piviot << " and moved it to index " << high << endl;
	}
	int part = partition(data, low, high, trace);
	QS(data, low, part - 1, choice, rng, trace);
	QS(data, part + 1, high, choice, rng, trace);

}

void QS(vector<int>& data, pivotchoice choice, mt19937& generator,
		bool trace/* = false*/) {
	if (!data.empty()) {
		QS(data, 0, static_cast<int>(data.size()) - 1, choice, generator, trace);
	}
}

void print(const vector<int>& data) {
	for (int val : data) {
		cout << val << ' ';
	}
	cout << endl;
}

double timeSort(const vector<int>& input, pivotchoice choice,
		mt19937& generator, int repetitions) {
	double totalMicroseconds = 0.0;

	for (int trial = 0; trial < repetitions; ++trial) {
		vector<int> data = input;

		auto start = chrono::steady_clock::now();
		QS(data, choice, generator, false);
		auto finish = chrono::steady_clock::now();

		if (!is_sorted(data.begin(), data.end())) {
			throw runtime_error("QuickSort produced an unsorted measured result.");
		}

		totalMicroseconds += chrono::duration<double, micro>(finish - start).count();
	}

	return totalMicroseconds / repetitions;
}

void runTimingCase(const string& label, const vector<int>& input,
		mt19937& generator) {
	const int repetitions = 5;
	const vector<pivotchoice> strategies = {
		pivotchoice::First, pivotchoice::Random, pivotchoice::MediumofThree
	};
	cout << "\n" << label << " input (" << input.size() << " values, " << repetitions << " trials each)\n";
	for (pivotchoice choice : strategies) {
		double average = timeSort(input, choice, generator, repetitions);
		cout << "  " << left << setw(16) << pivotName(choice) << fixed << setprecision(2) << average << " microseconds average\n";
	}
}

int QuickSort_demo() {
	random_device seedSource;
	mt19937 generator(seedSource());
	const vector<int> requiredFixedList = {29, 10, 14, 37, 13, 7, 42, 18, 5, 31};
	const vector<pivotchoice> strategies = {
		pivotchoice::First, pivotchoice::Random, pivotchoice::MediumofThree
	};
	cout << "QuickSort trace using the required fixed list:\n";
	for (pivotchoice choice : strategies) {
		vector<int> data = requiredFixedList;
		cout << "\n" << pivotName(choice) << " pivot\n";
		cout << "  before: ";
		print(data);
		QS(data, choice, generator, true);
		cout << "  after:  ";
		print(data);
		cout << "  sorted: " << boolalpha
			<< is_sorted(data.begin(), data.end()) << '\n';
	}
	const int timingSize = 5000;
	vector<int> randomInput(timingSize);
	uniform_int_distribution<int> values(0, timingSize * 10);
	for (int& value : randomInput) {
		value = values(generator);
	}
	vector<int> sortedInput = randomInput;
	sort(sortedInput.begin(), sortedInput.end());
	vector<int> reverseInput = sortedInput;
	reverse(reverseInput.begin(), reverseInput.end());
	cout << "\nTiming comparison (all measured outputs are checked with is_sorted):\n";
	runTimingCase("Random", randomInput, generator);
	runTimingCase("Already sorted", sortedInput, generator);
	runTimingCase("Reverse sorted", reverseInput, generator);
}
