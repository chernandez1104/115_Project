a.out: Timing_Cases.o insertion_merge.o QuickSort.o HeapSort.o linerSorting.o elementary_sorts.o
	g++ Timing_Cases.o insertion_merge.o QuickSort.o HeapSort.o linerSorting.o elementary_sorts.o -o a.out

Timing_Cases.o: Timing_Cases.cpp Timing_Cases.h HeapSortHeader.h
	g++ -std=c++17 -O2 -c Timing_Cases.cpp

insertion_merge.o: insertion_merge.cpp Timing_Cases.h
	g++ -std=c++17 -O2 -c insertion_merge.cpp

QuickSort.o: QuickSort.cpp Timing_Cases.h
	g++ -std=c++17 -O2 -c QuickSort.cpp

HeapSort.o: HeapSort.cpp HeapSortHeader.h Timing_Cases.h
	g++ -std=c++17 -O2 -c HeapSort.cpp

linerSorting.o: linerSorting.cpp Timing_Cases.h
	g++ -std=c++17 -O2 -c linerSorting.cpp

elementary_sorts.o: elementary_sorts.cpp Timing_Cases.h
	g++ -std=c++17 -O2 -c elementary_sorts.cpp

benchmark: a.out
	./a.out

clean:
	rm -f *.o a.out

.PHONY: benchmark clean
