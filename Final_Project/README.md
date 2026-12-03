# CSCI 115 Term Project
## Team Information
-**Team Name:**  Team 3
-**Team Members:** Celeste Hernandez, Ella Siadto, Manuel Escandon, Mary Zamora, Vanessa Diaz
## Language + Enviornment: 
-**Language:** c++
-**Compilers:** `g++` and `make`
-**CPU:** AMD Ryzen 7 5800x 8-core
-**RAM:** 32.0 GB DDR4 3600 MHZ
-**OS:** Windows 11 version 26H2
## How to Run Part 1:
This is comparing insertion sort, selection sort, bubble sort, merge sort, quicksort, heapsort, counting sort, and radix sort.
The program compares average runtime and key comparison for comparison based sorts.
### Compile 
From the starting directory:
```bash
cd part1_sorting/src
make
```
### Run
With no arguments provided in the command line it will run the default sizes of 100, 250, 500, 1000, 2000, 5000, 10000, 20000, 50000, 80000, 100000
```bash
make benchmark
```
or 
```bash
./a.out
```
To give command line arguments run it like this
```bash
./a.out 100 500
```
The timing code accepts sizes from 2 to 1000000. Large inputs can take a long time for quadratic sorts. QuickSort may also exhaust stact on larger inputs.
### Output
The program creates
```text
sorting_results.csv
```
It will hold the average time out of 100 runs for each input size and input order. It saves the results in the directory where the program runs.
### Clean
```bash
make clean
```
It will ensure that when recompiled it will be clean, ensure to run the command when recompiling the code as `sorting_results.csv` will overwrite the previous one or rename the file.

## How to Run Part 2:
This program determines whether two different elements in an array sum to a target value.
It has two implementations:
1. **Brute Force:** Checks pairs of elements. Its worst-case running time is O(n²), and it uses O(1) extra space.
2. **Optimized solution:** Sorts a copy of the array using merge sort, then searches using two pointers. Its worst-case running time is O(n log n), and it uses O(n) extra space.
### Compile
```bash
g++ main.cpp
```
### Run 
```bash
./a.out
```
This program does not take command line arguments so to test a different input, target will need to be changed in the program.

### Example Output
change the target to 20
```cpp
vector<int> arr = {1, 2, 3, 4, 5};
int x = 20;
```
The expected output:
```text
Brute Force: false
Efficient Solution: false
```
Both functions should return the same answer. Results are printed to the terminal; the program does not create an output file.

## Reproducing Graphs

### Step One: generate and open csv
1. Run part 1 program to get `sorting_results.csv`
2. Open csv into excel
### Step Two: create a run time pivot table
1. Click inside the csv data
2. Select insert pivot table, you might need to have the file convert in excel because it might just upload as a read only
3. Choose a new worksheet
4. Place the fields as follows:
   | Field | PivotTable area |
   |---|---|
   | `input_size` | Rows |
   | `algorithm` | Columns |
   | `average_time_microseconds` | Values |
   | `case` | Filters |
5. Filter case to best, worst, and average when  make the separate graphs
### Step Three: Creating the graphs
1. Select the from inside the pivot table and insert a chart.
2. Use input size for the horizontal axis and average time in microseconds for the vertical axis.
3. Create a separate graph for each of the three case selections.
4. Add a title, axis labels, a legend, and a numbered caption.
### Step 4: Compare Theory and Experiment
1. Add a column to the data for:
   ```text
   average time / predicted growth function
   ```
2. Use the appropriate growth function for each algorithm and case,
   such as:
   ```text
   n
   n * log₂(n)
   n²
   ```
3. Plot the ratio against input size. A roughly horizontal section is evidence consistent with the selected
growth function over the tested sizes. It does not prove the asymptotic bound.
### Step 5: Graph Time per Comparison
Create another PivotTable:
| Field | PivotTable area |
|---|---|
| `input_size` | Rows |
| `algorithm` | Columns |
| `time_per_comparison_microseconds` | Values |
| `case` | Filters |
Plot the comparison-based algorithms: insertion, selection, bubble,
merge, quicksort, and heapsort. Counting sort and radix sort have blank
key-comparison fields.
### Step 6: Save the Graphs
Save the workbook as an Excel workbook (`.xlsx`), for example:
```text
part1_sorting/data/sorting_graphs.xlsx
```
 
