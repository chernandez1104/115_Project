#ifndef Timing_Cases_H
#define Timing_Cases_H
#include <cstdint>
#include <random>
#include <vector>

extern std::uint64_t* comparisonCounter;
inline bool keyLess(int a, int b) { if (comparisonCounter) ++*comparisonCounter; return a < b; }
inline bool keyLessEqual(int a, int b) { if (comparisonCounter) ++*comparisonCounter; return a <= b; }
inline bool keyGreater(int a, int b) { if (comparisonCounter) ++*comparisonCounter; return a > b; }


void mergeSort(std::vector<int>& data, int left, int right);
void bubbleSort(std::vector<int>& data);
#endif
