#include <iostream>
#include <vector>
using namespace std;

// Brute-force Two-Sum : We see how the 2 loops go to on every pair to see
// if they will work IF they do add up to the target we need its true
// No matching pair it return false
bool bruteForce(vector<int>& arr, int x) {
    int n = arr.size();

    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if ((long long)arr[i] + arr[j] == x) {
                return true;
            }
        }
    }

    return false;
}

// Merge two sorted sections : We combine the two sorted sections into one
// Then compares both and puts the smaller in the vector,
// copies into orginal array.
void merge(vector<int>& arr, int left,
           int mid, int right) {

    vector<int> temp;

    int i = left;
    int j = mid + 1;

    while (i <= mid && j <= right) {
        if (arr[i] <= arr[j]) {
            temp.push_back(arr[i]);
            i++;
        } else {
            temp.push_back(arr[j]);
            j++;
        }
    }

    while (i <= mid) {
        temp.push_back(arr[i]);
        i++;
    }

    while (j <= right) {
        temp.push_back(arr[j]);
        j++;
    }

    for (int k = 0; k < temp.size(); k++) {
        arr[left + k] = temp[k];
    }
}

// Merge Sort: The array gets smaller until theres one number
// The merge function help combine it in order till the array is
// all through sorted.
void mergeSort(vector<int>& arr, int left, int right) {
    if (left >= right) {
        return;
    }

    int mid = left + (right - left) / 2;

    mergeSort(arr, left, mid);
    mergeSort(arr, mid + 1, right);

    merge(arr, left, mid, right);
}

// Efficient Two-Sum: Two pointer at the beginning anf end to find th two number
// to add up to the target.The pointer gets moved on if the sum
// is to big od little
bool efficientTwoSum(vector<int> arr, int x) {

    mergeSort(arr, 0, (int)arr.size() - 1);

    int left = 0;
    int right = (int)arr.size() - 1;

    while (left < right) {
        long long sum = (long long)arr[left] + arr[right];

        if (sum == x) {
            return true;
        } else if (sum < x) {
            left++;
        } else {
            right--;
        }
    }

    return false;
}
// The makes our array possible and se the target number were looking for
// Running the brute force and the algorithms showing the results
// We can test's different cases but changing the array and target.
int main() {

    vector<int> arr = {1, 2, 3, 4, 5};
    int x = 20;

    cout << boolalpha;

    cout << "Brute Force: "
         << bruteForce(arr, x) << endl;

    cout << "Efficient Solution: "
         << efficientTwoSum(arr, x) << endl;

    return 0;
}