a.out: Timing_Cases.o insertion_merge.o QuickSort.o binaryHeap_PiorityQueue.o linerSorting.o elementary_sorts.o
	g++ Timing_Cases.o insertion_merge.o QuickSort.o binaryHeap_PiorityQueue.o linerSorting.o elementary_sorts.o -o a.out

Timing_Cases.o: Timing_Cases.cc Timing_Cases.h HeapSortHeader.h
	g++ -std=c++17 -O2 -c Timing_Cases.cc

insertion_merge.o: insertion_merge.cc Timing_Cases.h
	g++ -std=c++17 -O2 -c insertion_merge.cc

QuickSort.o: QuickSort.cc Timing_Cases.h
	g++ -std=c++17 -O2 -c QuickSort.cc

binaryHeap_PiorityQueue.o: binaryHeap_PiorityQueue.cc HeapSortHeader.h Timing_Cases.h
	g++ -std=c++17 -O2 -c binaryHeap_PiorityQueue.cc

linerSorting.o: linerSorting.cc Timing_Cases.h
	g++ -std=c++17 -O2 -c linerSorting.cc

elementary_sorts.o: elementary_sorts.cc Timing_Cases.h
	g++ -std=c++17 -O2 -c elementary_sorts.cc

benchmark: a.out
	./a.out

clean:
	rm -f *.o a.out

.PHONY: benchmark clean
