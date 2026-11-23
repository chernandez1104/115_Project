#ifndef Timing_Cases_H
#define Timing_Cases_H
#include <cstdint>
#include <random>
#include <vector>

extern std::uint64_t* comparisonCounter;
inline bool keyLess(int a, int b) { if (comparisonCounter) ++*comparisonCounter; return a < b; }
inline bool keyLessEqual(int a, int b) { if (comparisonCounter) ++*comparisonCounter; return a <= b; }
inline bool keyGreater(int a, int b) { if (comparisonCounter) ++*comparisonCounter; return a > b; }

void insertionSort(std::vector<int>& data);
void mergeSort(std::vector<int>& data, int left, int right);
void selectionSort(std::vector<int>& data);
void bubbleSort(std::vector<int>& data);
//enum class pivotchoice { First, Random, MediumofThree };
//void QS(std::vector<int>& data, pivotchoice choice, std::mt19937& generator, bool trace = false);
void QS(std::vector<int>& data);
enum class Placement { reverseTravel, fowradExperiment };
struct Radix {
    std::vector<int> val;
    std::vector<int> first;
    std::vector<int> second;
    size_t passes = 0;
};
std::vector<int> CS(const std::vector<int>& input, int maxKey);
Radix RS(const std::vector<int>& input, int base, Placement place);
#endif
