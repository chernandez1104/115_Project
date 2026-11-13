#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include <cstddef>
#include <algorithm>
#include <stdexcept>

using namespace std;

using Count = unsigned long long;

const int HASHSIZE = 4001;

struct Entry {
	bool Occupied = false;
	string Word;
	Count Frequ = 0;
	Count Cost = 0;
	size_t IntSlot = 0;
};

struct UpdateTrace {
	size_t Token = 0;
	string Word;
	size_t PrevDistance = 0;
	size_t HomeSlot = 0;
	size_t FinalSlot = 0;
	size_t probs = 0;
	bool NewIns = false;
	bool Wrapped = false;
};

class Hash {
	public:
		explicit Hash(size_t cap) : slots(cap) {
			if (cap == 0) {
				throw invalid_argument("capacity must be bigger than zero");
			}
		}
		void update(const string& key) {
			size_t Start = HomeSlot(key);
			size_t Index = Start;
			size_t prob = 0;
			bool Wrapped = false;
			lastProb = 0;
			const size_t cap = slots.size();
			LastTrace.Word = key;
			LastTrace.PrevDistance = Distance;
			LastTrace.HomeSlot = Start;
			LastTrace.NewIns = false;
			LastTrace.Wrapped = false;
			for (size_t step = 0; step < cap; ++step) {
				++prob;
				Entry& curr = slots[Index];
				if (!curr.Occupied) {
					curr.Occupied = true;
					curr.Word = key;
					curr.Frequ = 1;
					curr.Cost = prob;
					++Distance;
					LastTrace.NewIns = true;
				}
				else if (curr.Word == key) {
					++curr.Frequ;
					curr.Cost += prob;
				}
				else {
					if (step + 1 < slots.size()) {
						if (Index == slots.size() - 1) {
							Wrapped = true;
						}
						Index = (Index + 1) % slots.size();
					}
					continue;
				}
				LastTrace.FinalSlot = Index;
				lastProb = prob;
				LastTrace.probs = lastProb;
				LastTrace.Wrapped = Wrapped;
				return;
			}
			lastProb = prob;
			throw overflow_error("array is full");
		}
		size_t size() const {
			return Distance;
		}
		size_t probs() const {
			return lastProb;
		}
		const UpdateTrace& lastTrace() const {
			return LastTrace;
		}
		size_t capacity() const { return slots.size(); }
		const vector<Entry>& entries() const {
			return slots;
		}
	private:
		vector<Entry> slots;
		size_t Distance = 0;
		size_t lastProb = 0;
		UpdateTrace LastTrace;
		size_t HomeSlot(const string& key) const {
			size_t h = 0;
			for (char ch : key) {
				h = (31 * h + static_cast<size_t>(97 + (ch - 'a')))
					% slots.size();
			}
			return h;
		}
};

struct Run { 
	explicit Run(size_t Cap) : table(Cap), Updates(Cap + 1, 0), Costs(Cap + 1, 0) {}
	Hash table;
	vector<Count> Updates;
	vector<Count> Costs;
	Count token = 0;
	Count totalProbs = 0;
	Count collisions = 0;
	size_t maxProbs = 0;
	Count maxOrder = 0;
	bool colliosion1000 = false;
	UpdateTrace firstCollision1000;
	UpdateTrace process (const string& word) {
		size_t prevSize = table.size();
		table.update(word);
		++token;
		size_t probs = table.probs();
		++Updates[prevSize];
		Costs[prevSize] += probs;
		totalProbs += probs;
		UpdateTrace trace = table.lastTrace();
		trace.Token = token;
		if (trace.NewIns and probs > 1) {
			++collisions;
			if (token > 1000 and !colliosion1000) {
				firstCollision1000 = trace;
					colliosion1000 = true;
			}
		}
		if (probs > maxProbs) {
			maxProbs = probs;
			maxOrder = token;
		}
		return trace;
	}
};

ifstream openInput(const string& path) {
	ifstream ins(path.c_str());
	if (!ins) {
		throw runtime_error("could not open file: " + path);
	}
	return ins;
}

void Headers() {
    cout << "Token\tWord\tPrevDistance\tHomeSlot\tFinalSlot\tProbes\tNewIns\tWrapped\n";
}

void Trace(const UpdateTrace& t) {
    cout << t.Token << '\t' << t.Word << '\t' << t.PrevDistance << '\t' << t.HomeSlot << '\t' << t.FinalSlot << '\t' << t.probs << '\t' << (t.NewIns ? "true" : "false") << '\t' << (t.Wrapped ? "true" : "false") << endl;
}

double ratio(Count numerator, Count denominator) {
    return static_cast<double>(numerator) / denominator;
}

void Summery(const Run& run) {
    Count Sum = 0, CostSum = 0, UpdateSum = 0, OccupySum = 0;
    for (const Entry& entry : run.table.entries()) {
        if (entry.Occupied) {
            Sum += entry.Frequ;
            CostSum += entry.Cost;
        }
    }
    for (size_t i = 0; i < run.Updates.size(); ++i) {
        UpdateSum += run.Updates[i];
        OccupySum += run.Costs[i];
    }
    cout << "Capacity: " << run.table.capacity() << endl;
    cout << "Tokens: " << run.token << endl;
    cout << "Distinct words: " << run.table.size() << endl;
    cout << "Total probes: " << run.totalProbs << endl;
    cout << "Average probes per token: " << endl;
    if (run.token) cout << ratio(run.totalProbs, run.token); else cout << "NA" << endl;
    cout << "Maximum probes in one update: " << run.maxProbs << endl;
    cout << "Earliest maximum token: " << endl;
    if (run.token) cout << run.maxOrder; else cout << "NA" << endl;
    cout << "Colliding new insertions: " << run.collisions << endl;
    cout << "Final load factor: " << static_cast<double>(run.table.size()) / run.table.capacity() << endl;
    cout << "Frequency sum: " << Sum << (Sum == run.token ? " [pass]" : " [FAIL]") << endl;
    cout << "Word cost sum: " << CostSum << (CostSum == run.totalProbs ? " [pass]" : " [FAIL]") << endl;
    cout << "Occupancy update sum: " << UpdateSum << (UpdateSum == run.token ? " [pass]" : " [FAIL]") << endl;
    cout << "Occupancy cost sum: " << OccupySum << (OccupySum == run.totalProbs ? " [pass]" : " [FAIL]") << endl;
}

void Words(const Run& run) {
    cout << "Slot\tWord\tFrequency\tWordCost\tAverage\n";
    const vector<Entry>& entries = run.table.entries();
    for (size_t i = 0; i < entries.size(); ++i) {
        const Entry& entry = entries[i];
        if (entry.Occupied)
            cout << i << '\t' << entry.Word << '\t' << entry.Frequ << '\t' << entry.Cost << '\t' << ratio(entry.Cost, entry.Frequ) << '\n';
    }
}

void Occupancy(const Run& run) {
    cout << "Occupancy\tUpdates\tCost\tAverage\n";
    size_t largest = 0;
    for (size_t i = 0; i <= run.table.size(); ++i) {
        cout << i << '\t' << run.Updates[i] << '\t' << run.Costs[i] << '\t';
        if (run.Updates[i]) cout << ratio(run.Costs[i], run.Updates[i]); else cout << "NA";
        cout << '\n';
        if (run.Costs[i] > run.Costs[largest]) largest = i;
    }
    cout << "Largest total cost bucket: " << largest << " (cost " << run.Costs[largest] << ")\n";
    cout << "Overall mean probes per update: ";
    if (run.token) cout << ratio(run.totalProbs, run.token); else cout << "NA";
    cout << "\nAverages for occupancies 1 through " << run.table.size() << ":\n";
    for (size_t i = 1; i <= run.table.size(); ++i) {
        if (i > 1) cout << ',';
        if (run.Updates[i]) cout << ratio(run.Costs[i], run.Updates[i]); else cout << "NA";
    }
    cout << '\n';
}

// Call runAll("RomeoAndJuliet.txt") from main when you want the results.
void runAll(const string& path) {
    cout << fixed << setprecision(2);
    string word;
    Run prefix(HASHSIZE);
    ifstream prefixInput = openInput(path);
    cout << "=== A: First 1000 tokens, capacity 4001 ===" << endl;
    Headers();
    while (prefix.token < 1000 && prefixInput >> word) Trace(prefix.process(word));
    if (prefix.token < 1000) cerr << "Warning: fewer than 1000 tokens." << endl;
    Summery(prefix);
    Words(prefix);
    Run full(HASHSIZE);
    ifstream fullInput = openInput(path);
    cout << endl;
    cout << "=== B/C/D: Complete file, capacity 4001 ===" << endl;
    Headers();
    while (fullInput >> word) Trace(full.process(word));
    Summery(full);
    cout << "First colliding new insertion after token 1000:\n";
    if (full.colliosion1000) { Headers(); Trace(full.firstCollision1000); }
    else cout << "None found.\n";
    Words(full);
    Occupancy(full);
    vector<string> selected;
    ifstream diagnosticInput = openInput(path);
    while (selected.size() < 16 && diagnosticInput >> word) {
        if (find(selected.begin(), selected.end(), word) == selected.end())
            selected.push_back(word);
    }
    Run diagnostic(17);
    bool foundWrap = false;
    UpdateTrace firstWrap;
    cout << endl;
    cout << "=== B diagnostic: First 16 distinct words, capacity 17 ===" << endl;
    Headers();
    for (const string& key : selected) {
        UpdateTrace trace = diagnostic.process(key);
        Trace(trace);
        if (trace.Wrapped && !foundWrap) { firstWrap = trace; foundWrap = true; }
    }
    if (selected.size() < 16) cerr << "Warning: fewer than 16 distinct words." << endl;
    cout << "First insertion that wrapped: " << endl;
    if (foundWrap) { Headers(); Trace(firstWrap); } else cout << "None found." << endl;
    Run comparison(8009);
    ifstream comparisonInput = openInput(path);
    cout << "\n=== E: Complete file, capacity 8009 ===\n";
    while (comparisonInput >> word) comparison.process(word);
    Summery(comparison);
    Words(comparison);
    Occupancy(comparison);
    cout << endl;
    cout << "=== E: Capacity comparison ===" << endl;
    cout << "Measurement\t4001\t8009" << endl;
    cout << "Tokens\t" << full.token << '\t' << comparison.token << endl;
    cout << "Distinct words\t" << full.table.size() << '\t' << comparison.table.size() << endl;
    cout << "Total probes\t" << full.totalProbs << '\t' << comparison.totalProbs << endl;
    cout << "Average probes\t" << endl;
    if (full.token) cout << ratio(full.totalProbs, full.token); else cout << "NA" << endl;
    cout << '\t';
    if (comparison.token) cout << ratio(comparison.totalProbs, comparison.token); else cout << "NA" << endl;
    cout << "Maximum probes\t" << full.maxProbs << '\t' << comparison.maxProbs << endl;
    cout << "Colliding insertions\t" << full.collisions << '\t' << comparison.collisions << endl;
    cout << "Load factor\t" << static_cast<double>(full.table.size()) / full.table.capacity() << endl;
    cout << '\t' << static_cast<double>(comparison.table.size()) / comparison.table.capacity() << endl;
    cout << "Probes saved (4001 minus 8009): ";
    if (full.totalProbs >= comparison.totalProbs) cout << full.totalProbs - comparison.totalProbs;
    else cout << '-' << comparison.totalProbs - full.totalProbs;
    cout << endl;
    vector<const Entry*> first, second;
    for (const Entry& entry : full.table.entries()) if (entry.Occupied) first.push_back(&entry);
    for (const Entry& entry : comparison.table.entries()) if (entry.Occupied) second.push_back(&entry);
    const auto byWord = [](const Entry* a, const Entry* b) { return a->Word < b->Word; };
    sort(first.begin(), first.end(), byWord);
    sort(second.begin(), second.end(), byWord);
    bool same = first.size() == second.size();
    for (size_t i = 0; same && i < first.size(); ++i)
        if (first[i]->Word != second[i]->Word || first[i]->Frequ != second[i]->Frequ) same = false;
    cout << "All word frequencies agree: " << (same ? "[pass]" : "[FAIL]") << endl;
}

int main() {
	try {
		runAll("RomeoAndJuliet.txt");
	} catch (const exception& error) {
		cerr << "Error: " << error.what() << endl;
		return 1;
	}
	return 0;
}
