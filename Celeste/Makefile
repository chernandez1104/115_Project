a.out: Timing_Cases.o InsertionSort.o QuickSort.o binaryHeap_PiorityQueue.o linerSorting.o SelectionSort.o mergeSort.o bubbleSort.o
	g++ Timing_Cases.o InsertionSort.o QuickSort.o binaryHeap_PiorityQueue.o linerSorting.o SelectionSort.o mergeSort.o bubbleSort.o -o a.out

Timing_Cases.o: Timing_Cases.cc Timing_Cases.h HeapSortHeader.h
	g++ -std=c++17 -O2 -c Timing_Cases.cc

InsertionSort.o: InsertionSort.cc Timing_Cases.h
	g++ -std=c++17 -O2 -c InsertionSort.cc

QuickSort.o: QuickSort.cc Timing_Cases.h
	g++ -std=c++17 -O2 -c QuickSort.cc

binaryHeap_PiorityQueue.o: binaryHeap_PiorityQueue.cc HeapSortHeader.h Timing_Cases.h
	g++ -std=c++17 -O2 -c binaryHeap_PiorityQueue.cc

linerSorting.o: linerSorting.cc Timing_Cases.h
	g++ -std=c++17 -O2 -c linerSorting.cc

SelectionSort.o: SelectionSort.cc Timing_Cases.h
	g++ -std=c++17 -O2 -c SelectionSort.cc

mergeSort.o: mergeSort.cc Timing_Cases.h
	g++ -std=c++17 -O2 -c mergeSort.cc

bubbleSort.o: bubbleSort.cc Timing_Cases.h
	g++ -std=c++17 -O2 -c bubbleSort.cc

benchmark: a.out
	./a.out

clean:
	rm -f *.o a.out

.PHONY: benchmark clean
