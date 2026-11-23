# CSCI 115 Term Project
## Team Information
-**Team Name:**  Team 3
-**Team Members:** Celeste Hernandez, Ella Siadto, Manuel Escandon, Mary Zamora, Nancy Garcia, Vanessa Diaz
## Language + Enviorment: 
-**Compilers:** c++, compiled with g++ and make
-**CPU:** AMD Ryzen 7 5800x 8-core
-**RAM:** 32.0 GB DDR4 3600 MHZ
-**OS:** Windows 11 version 26H2
## How to Run Part 1:
This is comparing insertion sort, selection sort, bubble sort, merge sort, quicksort, heapsort, counting sort, and radix sort.
### Compile 
```bash
cd part1_sorting/src
make
```
### Run
To run you can use 
```bash
make benchmark
```
or 
```bash
./a.out
```
The program test each algorith 100 times for each input size and input order. It saves the results into `sorting_results.csv` in the diectroy where the program runs.
It will run the defalut sizes unless given command line arguments like
```bash
./a.out 100 500
```
### Clean
To clean run
```bash
make clean
```
It will ensure that when recompiled it will be clean, ensure to run the command when recompiling the code as `sorting_results.csv` will overwrite the previous one or rename the file.

##How to Run Part 2:
**Language and Version:** c++ 
### Compile
```bash
g++
```
### Run 
```bash
./a.out
```
Describe program

## Reproducing Graphs

### Part 1
1. Run part 1 program to get `sorting_results.csv`
2. open csv into excel
3. plot input size against average runtime for each algorithm
4. make seperate graphs for sorted, random, and reverse

 
