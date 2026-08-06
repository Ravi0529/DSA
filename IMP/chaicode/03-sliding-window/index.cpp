#include <iostream>
#include <vector>
#include <unordered_map>
#include <set>
#include <algorithm>
#include <unordered_set>
#include <string>
#include <climits>
using namespace std;

// MAXIMUM AVERAGE SUBARRAY I (brute force) --> O(n.k) time and O(1) space
double findMaxAverage0(vector<int>& arr, int k) {
    double maxAvg = INT_MIN;
    int n = arr.size();

    for (int i = 0; i <= n - k; i++) {
        double sum = 0;
        for (int j = i; j < i + k; j++) {
            sum += arr[j];
        }
        double currAvg = sum / k;
        maxAvg = max(currAvg, maxAvg);
    }

    return maxAvg;
}

// MAXIMUM AVERAGE SUBARRAY I (optimal) --> O(n) time and O(1) space
double findMaxAverage(vector<int>& arr, int k) {
    double currentSum = 0;

    for (int i = 0; i < k; i++) {
        currentSum += arr[i];
    }

    double maxSum = currentSum;

    for (int i = k; i < arr.size(); i++) {
        currentSum += arr[i] - arr[i - k];
        maxSum = max(currentSum, maxSum);
    }

    return maxSum / k;
}

int main() {
    // MAXIMUM AVERAGE SUBARRAY I
    vector<int> arrRange = {1, 12, -5, -6, 50, 3};
    int k = 4;
    double maxAvg = findMaxAverage(arrRange, k);
    cout << maxAvg << endl;
}
