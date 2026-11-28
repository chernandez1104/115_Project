a.out: Timing_Cases.o InsertionSort.o QuickSort.o HeapSort.o linerSorting.o SelectionSort.o mergeSort.o bubbleSort.o
	g++ Timing_Cases.o InsertionSort.o QuickSort.o HeapSort.o linerSorting.o SelectionSort.o mergeSort.o bubbleSort.o -o a.out

Timing_Cases.o: Timing_Cases.cpp Timing_Cases.h HeapSortHeader.h
	g++ -std=c++17 -O2 -c Timing_Cases.cpp

InsertionSort.o: InsertionSort.cpp Timing_Cases.h
	g++ -std=c++17 -O2 -c InsertionSort.cpp

QuickSort.o: QuickSort.cpp Timing_Cases.h
	g++ -std=c++17 -O2 -c QuickSort.cpp

HeapSort.o: HeapSort.cpp HeapSortHeader.h Timing_Cases.h
	g++ -std=c++17 -O2 -c HeapSort.cpp

linerSorting.o: linerSorting.cpp Timing_Cases.h
	g++ -std=c++17 -O2 -c linerSorting.cpp

SelectionSort.o: SelectionSort.cpp Timing_Cases.h
	g++ -std=c++17 -O2 -c SelectionSort.cpp

mergeSort.o: mergeSort.cpp Timing_Cases.h
	g++ -std=c++17 -O2 -c mergeSort.cpp

bubbleSort.o: bubbleSort.cpp Timing_Cases.h
	g++ -std=c++17 -O2 -c mergeSort.cpp

benchmark: a.out
	./a.out

clean:
	rm -f *.o a.out

.PHONY: benchmark clean
