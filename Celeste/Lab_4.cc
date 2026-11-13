#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int recurMax(const vector<int>& data, int left, int right, int& callCount, int currDepth, int& maxDepth) {
	callCount++;
	if (currDepth > maxDepth) {
		 maxDepth = currDepth;
	}
	if (left > right) { return 0; }
	if (left == right) { return data[left]; }
	int mid = left + (right - left) / 2;
	int leftMax = recurMax(data, left, mid, callCount, currDepth + 1, maxDepth);
	int rightMax = recurMax(data, mid + 1, right, callCount, currDepth + 1, maxDepth);
	return max(leftMax, rightMax);
}

int recurBS(const vector<int>& data, int left, int right, int target, int& callCount, int currDepth, int& maxDepth) {
	callCount++;
	if (currDepth > maxDepth) { maxDepth = currDepth; }
	if (left > right) { return -1; }
	int mid = left + (right - left) / 2;
	if (data[mid] == target) { return mid; }
	else if (data[mid] > target) {
		return recurBS(data, left,  mid -1, target, callCount, currDepth + 1, maxDepth);
	}
	else {
		return recurBS(data, mid + 1, right, target, callCount, currDepth + 1, maxDepth);
	}
}

int main() {
	int n = 64;
	vector<int> data;
	for (int i = 1; i <= n; i++) {
		data.push_back(i);
	}
	int target = 65;
	int callCount = 0;
	int maxDepth = 0;
	int maxVal = recurMax(data, 0, data.size() - 1, callCount, 1, maxDepth);
	cout << "Max value" << endl;
	cout << "callCount: " << callCount << endl;
	cout << "maxDepth: " << maxDepth << endl;
	cout << "maxVal: " << maxVal << endl;
	cout << "Binary search" << endl;
	sort(data.begin(),data.end());
	callCount = 0;
	maxDepth = 0;
	int result = recurBS(data, 0, data.size() - 1, target, callCount, 1, maxDepth);
	cout << "callCount: " << callCount << endl;
	cout << "maxDepth: " << maxDepth << endl;
	if (result != -1) { 
	cout << "target found at: " << result << endl;
	}
	else {
		cout << "target not found" << endl;
	}
}
