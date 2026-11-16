#include <iostream>
#include "Timing_Cases.h"
#include <stdexcept>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <cmath>
#include <algorithm>
#include <cstdint>
#include <cstddef>

using namespace std;

using Count = uint64_t;

struct Record {
	int key;
	size_t row;
};

/*enum class Placement {
	reverseTravel, 
	fowradExperiment
};*/

/*struct Radix {
	vector<int> val;
	vector<int> first;
	vector<int> second;
	size_t passes = 0;
};*/

struct Bucket {
	vector<double> val;
	vector<size_t> size;
	size_t maxSize = 0;
	size_t maxIndx = 0;
	size_t empties = 0;
	Count shifts = 0;
	Count pairs = 0;
};

bool Acsending(const vector<int>& val) {
	return is_sorted(val.begin(), val.end());
}

bool Acsending(const vector<double>& val) {
	return is_sorted(val.begin(), val.end());
}

int MaxKey(const vector<int>& val) {
	if (val.empty()) {
		throw runtime_error("data set is empty");
	}
	return *max_element(val.begin(), val.end());
}

bool SameRecord(const vector<Record>& first, const vector<Record>& second) {
	if (first.size() != second.size()) {
		return false;
	}
	for (size_t i = 0; i < first.size(); ++i) {
		if (first[i].key != second[i].key or first[i].row != second[i].row) {
			return false;
		}
	}
	return true;
}

void PassFail(const string& lable, bool pass) {
	cout << lable << ": " << (pass ? "pass" : "fail") << endl; 
}



vector<int> ReadIntCvs(const string& path) {
	ifstream file(path);
	if (!file.is_open()) {
		cerr << "failed to open " << path << endl;
		exit(1);
	}
	string header;
	if (!getline(file, header) or header.empty()) {
		throw runtime_error("missing header " + path);
	}
	string line;
	vector<int> data;
	data.reserve(100000);
	while (getline(file, line)) {
		if (line.empty()) continue;
		int val = stoi(line);
		if (val < 0) {
			cerr << "val can not be less then zero " << val << endl;
			exit(1);
		}
		data.push_back(val);
	}
	if (data.size() != 100000) {
		cerr << "expected 100000, read " << data.size() << endl;
	}
	return data;
}

vector<double> ReadRealCsv(const string& path) {
	ifstream file(path);
	if (!file.is_open()) {
		cerr << "failed to open " << path << endl;
		exit(1);
	}
	string header;
	if (!getline(file, header) or header.empty()) {
		throw runtime_error("missing header " + path);
	}
	string line;
	vector<double> data;
	data.reserve(100000);
	while (getline(file, line)) {
		if(line.empty()) continue;
		double val = stod(line);
		if (val < 0.0 or val >= 1.0) {
			cerr << "invalid value " << val << endl;
			exit(1);
		}
		data.push_back(val);
	}
	if (data.size() != 100000) {
		throw runtime_error("expected 100000 data rows in " + path +  ", read " + to_string(data.size()));
	}
	return data;
}

vector<int> CS(const vector<int>& input, int maxKey) {
	vector<Count> count(maxKey + 1, 0);
	for (int key : input) {
		++count[key];
	}
	for (int i = 1; i <= maxKey; ++i) {
		count[i] += count[i - 1];
	}
	vector<int> output(input.size());
	for (size_t i = input.size(); i > 0; --i) {
		size_t indx = i - 1;
		int key = input[indx];
		output[--count[key]] = key;
	}
	return output;
}

vector<Record> CSR(const vector<Record>& input, int maxKey, Placement place) {
	vector<Count> count(maxKey + 1, 0);
	for (const auto& rec : input) {
		++count[rec.key];
	}
	for (int i = 1; i <= maxKey; ++i) {
		count[i] += count[i - 1];
	}
	vector<Record> output(input.size());
	if (place == Placement::reverseTravel) {
		for (size_t i = input.size(); i > 0; --i) {
			size_t indx = i - 1;
			int key = input[indx].key;
			output[--count[key]] = input[indx];
		}
	} 
	else {
		for (size_t i = 0; i < input.size(); ++i) {
			int key = input[i].key;
			output[--count[key]] = input[i];
		}
	}
	return output;
}

Count CASV(const vector<Record>& output) {
	Count vio = 0;
	for (size_t i = 0; i < output.size() - 1; ++i) {
		if (output[i].key == output[i + 1].key and output[i].row > output[i + 1].row) {
			++vio;
		}
	}
	return vio;
}

vector<int> DCP(const vector<int>& input, int base, Count exp, Placement place) {
    if (base < 2 or exp == 0) {
        throw invalid_argument("invalid radix or exp");
    }
    vector<Count> counts(base, 0);
    for (int key : input) {
        int digit = (key / exp) % base;
        ++counts[digit];
    }
    for (int digit = 1; digit < base; ++digit) {
        counts[digit] += counts[digit - 1];
    }
    vector<int> output(input.size());
    if (place == Placement::reverseTravel) {
        for (size_t i = input.size(); i > 0; --i) {
            size_t indx = i - 1;
            int digit = (input[indx] / exp) % base;
            output[--counts[digit]] = input[indx];
        }
    } else {
        for (size_t i = 0; i < input.size(); ++i) {
            int digit = (input[i] / exp) % base;
            output[--counts[digit]] = input[i];
        }
    }
    return output;
}

Radix RS(const vector<int>& input, int base, Placement place) {
	Radix result;
	result.val = input;
	if (input.empty()) {
		return result;
	}
	int maxKey = MaxKey(input);
	if (maxKey == 0) {
		return result;
	}
	Count exp = 1;
	while(maxKey / exp > 0) {
		result.val = DCP(result.val, base, exp, place);
		++result.passes;
		if (result.passes == 1) {
			result.first = result.val;
		}
		else if (result.passes == 2) {
			result.second = result.val;
		}
		if (exp > maxKey / base) {
			break;
		}
		exp *= base;
	}
	return result;
}

Count CAD(const vector<int>& output) {
    Count descents = 0;
    for (size_t i = 1; i < output.size(); ++i) {
        if (output[i - 1] > output[i]) {
            ++descents;
        }
    }
    return descents;
}

void ISB(vector<double>& bucket, Count& shifts) {
	for (size_t i = 1; i < bucket.size(); ++i) {
		double key = bucket[i];
		size_t j = i;
		while (j > 0 && bucket[j - 1] > key) {
			bucket[j] = bucket[j - 1];
			--j;
			++shifts;
		}
		bucket[j] = key;
	}
}

Bucket BS(const vector<double>& input, size_t count) {
	if (count == 0) {
		throw invalid_argument("must be positive.");
	}
	vector<vector<double>> buckets(count);
	for (double val : input) {
		if (val < 0.0 || val >= 1.0) {
			throw invalid_argument("data must be in [0, 1).");
		}
		size_t index = static_cast<size_t>(floor(count * val));
		buckets[index].push_back(val);
	}
	Bucket result;
	result.size.resize(count);
	for (size_t i = 0; i < count; ++i) {
		result.size[i] = buckets[i].size();
		if (result.size[i] == 0) {
			++result.empties;
		}
		if (result.size[i] > result.maxSize) {
			result.maxSize = result.size[i];
			result.maxIndx = i;
		}
		Count size = result.size[i];
		result.pairs += size * (size - 1) / 2;
	}
	result.val.reserve(input.size());
	for (vector<double>& bucket : buckets) {
		ISB(bucket, result.shifts);
		result.val.insert(result.val.end(), bucket.begin(), bucket.end());
	}
	return result;
}

vector<Count> BPC(const vector<int>& input, int maxKey) {
	vector<Count> prefix(maxKey + 1, 0);
	for (int key : input) {
		++prefix[key];
	}
	for (int i = 1; i <= maxKey; ++i) {
		prefix[i] += prefix[i - 1];
	}
	return prefix;
}

Count CIR(const vector<Count>& prefix, int low, int high) {
	if (low < 0 || high < low || high >= prefix.size()) {
		throw invalid_argument("out of bounds.");
	}
	if (low == 0) {
		return prefix[high];
	}
	return prefix[high] - prefix[low - 1];
}

void SectionA(const vector<int>& dataA, const vector<int>& dataB) {
	cout << "--- Section A: Counting sort and resource use ---" << endl;
	int maxA = MaxKey(dataA);
	int maxB = MaxKey(dataB);
	vector<Count> freqA(maxA + 1, 0);
	for(int k : dataA) freqA[k]++;
	cout << "Dataset A: Frequency of key 42 = " << freqA[42] << endl;;
	vector<int> sortedA = CS(dataA, maxA);
	vector<int> sortedB = CS(dataB, maxB);
	vector<int> refA = dataA; 
	sort(refA.begin(), refA.end());
	vector<int> refB = dataB; 
	sort(refB.begin(), refB.end());
	PassFail("Dataset A output length", sortedA.size() == refA.size());
	PassFail("Dataset A ascending order", Acsending(sortedA));
	PassFail("Dataset A exact reference match", sortedA == refA);
	PassFail("Dataset B output length", sortedB.size() == refB.size());
	PassFail("Dataset B ascending order", Acsending(sortedB));
	PassFail("Dataset B exact reference match", sortedB == refB);
	cout << "Dataset B: Value at sorted position 50000 = " << sortedB[49999] << endl;
	cout << "Dataset A count slots = " << maxA + 1 << ", payload bytes = " << (maxA + 1) * 8 << endl;
	cout << "Dataset B count slots = " << maxB + 1 << ", payload bytes = " << (maxB + 1) * 8 << endl;
	vector<int> alteredA = sortedA;
	auto it = find(alteredA.rbegin(), alteredA.rend(), 42);
	vector<int>::reverse_iterator last42 = find(alteredA.rbegin(), alteredA.rend(), 42);
	if (last42 == alteredA.rend()) {
		throw runtime_error("Dataset A did not contain key 42.");
	}
	*last42 = 43;
	PassFail("Altered vector length check", alteredA.size() == refA.size());
	PassFail("Altered vector ascending order check", Acsending(alteredA));
	PassFail("Altered vector exact equality check", alteredA == refA);
}

void printRowsFor42(const vector<Record>& records, const string& label) {
	cout << label;
	for (const Record& record : records) {
		if (record.key == 42) {
			cout << record.row << ' ';
		}
	}
	cout << '\n';
}

void SectionB(const vector<int>& dataA) {
	cout << "--- Section B: Tagged records and stability ---\n";
	size_t sampleSize = 2000;
	vector<Record> sample;
	sample.reserve(sampleSize);
	for (size_t i = 0; i < sampleSize; ++i) {
		sample.push_back({dataA[i], i + 1});
	}
	int maxKey = 0;
	for (const auto& r : sample) {
		if (r.key > maxKey) {
			maxKey = r.key;
		}
	}
	vector<Record> stableOutput = CSR(sample, maxKey, Placement::reverseTravel);
	vector<Record> stableReference = sample;
	stable_sort(stableReference.begin(), stableReference.end(),[](const Record& left, const Record& right) {return left.key < right.key;});
	printRowsFor42(stableOutput, "Stable run row tags for key 42: ");
	PassFail("Stable run exact tagged reference match", SameRecord(stableOutput, stableReference));
	vector<Record> forwardOutput = CSR(sample, maxKey, Placement::fowradExperiment);
	printRowsFor42(forwardOutput, "Forward run row tags for key 42: ");
	cout << "Forward run adjacent stability violations = " << CASV(forwardOutput) << endl;
	bool forwardAscending = true;
	for (size_t i = 1; i < forwardOutput.size(); ++i) {
		if (forwardOutput[i - 1].key > forwardOutput[i].key) {
			forwardAscending = false;
		}
	}
	PassFail("Forward run ordinary key sortedness", forwardAscending);
	PassFail("Forward run exact tagged stable-reference match", SameRecord(forwardOutput, stableReference));
	vector<Record> twiceForwardOutput = CSR(forwardOutput, maxKey, Placement::fowradExperiment);
	PassFail("Once-forward output matches stable result", SameRecord(forwardOutput, stableOutput));
	PassFail("Twice-forward output matches stable result", SameRecord(twiceForwardOutput, stableOutput));
}

void PRS(const string& dataset, int base, const Radix& run, const vector<int>& reference) {
	Count work = run.passes *(reference.size() + base);
	cout << dataset << ", base " << base << ": passes = " << run.passes << ", count slots per pass = " << base << ", W = " << work << endl;
	PassFail(dataset + ", base " + to_string(base) + " output length", run.val.size() == reference.size());
	PassFail(dataset + ", base " + to_string(base) + " ascending order", Acsending(run.val));
	PassFail(dataset + ", base " + to_string(base) + " exact reference match", run.val == reference);
}

void SectionC(const vector<int>& dataC) {
	cout << "--- Section C: LSD radix-sort experiments ---" << endl;
	vector<int> reference = dataC;
	sort(reference.begin(), reference.end());
	Radix base10 = RS(dataC, 10, Placement::reverseTravel);
	Radix base100 = RS(dataC, 100, Placement::reverseTravel);
	Radix base1000 = RS(dataC, 1000, Placement::reverseTravel);
	PRS("Dataset C", 10, base10, reference);
	PRS("Dataset C", 100, base100, reference);
	PRS("Dataset C", 1000, base1000, reference);
	if (!base100.first.empty()) {
		cout << "Base 100 first whole value after pass 1 = " << base100.first[0] << endl;
	}
	if (base10.second.size() >= 1000) {
		cout << "Base 10 whole value at position 1000 after pass 2 = " << base10.second[999] << endl;
	}
	Radix forward = RS(dataC, 10, Placement::fowradExperiment);
	vector<int> forwardReference = forward.val;
	sort(forwardReference.begin(), forwardReference.end());
	cout << "Forward base-10 adjacent descents = " << CAD(forward.val) << endl;
	PassFail("Forward base-10 final ascending order", Acsending(forward.val));
	PassFail("Forward base-10 preserves all original values and frequencies", forwardReference == reference);
}

void PBSizes(const vector<size_t>& sizes) {
	cout << "Bucket sizes: ";
	for (size_t size : sizes) {
		cout << size << ' ';
	}
	cout << endl;
}

void PBS(const string& dataset, const Bucket& run, const vector<double>& reference, bool showSizes) {
	if (showSizes) {
		PBSizes(run.size);
	}
	cout << dataset << ": largest occupancy = " << run.maxSize << ", largest bucket index = " << run.maxIndx << ", empty buckets = " << run.empties << endl;
	cout << dataset << ": occupancy pair count P = " << run.pairs << ", insertion-sort shifts = " << run.shifts << endl;
	PassFail(dataset + " output length", run.val.size() == reference.size());
	PassFail(dataset + " ascending order", Acsending(run.val));
	PassFail(dataset + " exact reference match", run.val == reference);
}

void SectionD(const vector<double>& dataD, const vector<double>& dataE) {
	cout << "--- Section D: Bucket-sort experiments (100 buckets) ---" << endl;
	const size_t sampleSize = 2000;
	if (dataD.size() < sampleSize || dataE.size() < sampleSize) {
		throw runtime_error("Dataset D or E has fewer than 2000 data rows.");
	}
	vector<double> sampleD(dataD.begin(), dataD.begin() + sampleSize);
	vector<double> sampleE(dataE.begin(), dataE.begin() + sampleSize);
	vector<double> referenceD = sampleD;
	vector<double> referenceE = sampleE;
	sort(referenceD.begin(), referenceD.end());
	sort(referenceE.begin(), referenceE.end());
	Bucket runD = BS(sampleD, 100);
	Bucket runE = BS(sampleE, 100);
	cout << "Dataset D: sample size = 2000, bucket count = 100\n";
	PBS("Dataset D", runD, referenceD, true);
	cout << "Dataset E: sample size = 2000, bucket count = 100\n";
	PBS("Dataset E", runE, referenceE, true);
}

void SectionE(const vector<int>& dataA, const vector<int>& dataB, const vector<double>& dataE) {
	cout << "--- Section E: Design experiments and interval query ---" << endl;
	const size_t sampleSize = 2000;
	if (dataE.size() < sampleSize) {
		throw runtime_error("Dataset E has fewer than 2000 data rows.");
	}
	vector<double> sampleE(dataE.begin(), dataE.begin() + sampleSize);
	vector<double> referenceE = sampleE;
	sort(referenceE.begin(), referenceE.end());
	Bucket runE1000 = BS(sampleE, 1000);
	cout << "Dataset E: sample size = 2000, bucket count = 1000" << endl;
	PBS("Dataset E with 1000 buckets", runE1000, referenceE, false);
	vector<int> referenceB = dataB;
	sort(referenceB.begin(), referenceB.end());
	Radix radixB = RS(dataB, 1000, Placement::reverseTravel);
	PRS("Dataset B", 1000, radixB, referenceB);
	if (radixB.second.size() >= 12345) {
		cout << "Dataset B base-1000 value at position 12345 after pass 2 = " << radixB.second[12344] << endl;
	}
	int maximumB = MaxKey(dataB);
	Count directSlots = maximumB + 1;
	cout << "Base-1000 radix count slots = 1000; meets 1000-slot limit: YES\n";
	cout << "Dataset B direct-counting slots = " << directSlots << "; meets 1000-slot limit: " << (directSlots <= 1000 ? "YES" : "NO") << endl;
	int maximumA = MaxKey(dataA);
	vector<Count> prefix = BPC(dataA, maximumA);
	Count prefixAnswer = CIR(prefix, 40, 60);
	Count directAnswer = 0;
	for (int value : dataA) {
		if (value >= 40 && value <= 60) {
			++directAnswer;
		}
	}
	cout << "Dataset A inclusive interval [40, 60] prefix-count answer = " << prefixAnswer << endl;
	cout << "Dataset A inclusive interval [40, 60] direct-scan answer = " << directAnswer << endl;
	PassFail("Prefix query matches direct scan", prefixAnswer == directAnswer);
	Count zeroStartTest = CIR(prefix, 0, 0);
	cout << "Valid interval [0, 0] count = " << zeroStartTest << endl;
}

int liner_sorting_demo() {
	vector<int> dataA = ReadIntCvs("Dataset A.csv");
	vector<int> dataB = ReadIntCvs("Dataset B.csv");
	vector<int> dataC = ReadIntCvs("Dataset C.csv");
	vector dataD = ReadRealCsv("Dataset D.csv");
	vector dataE = ReadRealCsv("Dataset E.csv");
	SectionA(dataA, dataB);
	SectionB(dataA);
	SectionC(dataC);
	SectionD(dataD, dataE);
	SectionE(dataA, dataB, dataE);
}
