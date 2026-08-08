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

// MAXIMUM SUM OF DISTINCT SUBARRAYS WITH LENGTH K (brute force) --> O(n.k) time and O(k) space
long long maximumSubarraySum0(vector<int>& arr, int k) {
    long long maxSum = 0;
    int n = arr.size();

    for (int i = 0; i <= n - k; i++) {
        unordered_set<int> window;
        long long currSum = 0;
        bool isValid = true;

        for (int j = i; j < i + k; j++) {
            if (window.count(arr[j])) {
                isValid = false;
                break;
            }
            window.insert(arr[j]);
            currSum += arr[j];
        }

        if (isValid) {
            maxSum = max(currSum, maxSum);
        }
    }

    return maxSum;
}
// MAXIMUM SUM OF DISTINCT SUBARRAYS WITH LENGTH K (optimal) --> O(n) time and O(k) space
long long maximumSubarraySum(vector<int>& arr, int k) {
    long long maxSum = 0;
    long long currSum = 0;
    unordered_set<int> window;
    int left = 0;

    for (int right = 0; right < arr.size(); right++) {
        while (window.count(arr[right]) || (right - left + 1) > k) {
            currSum -= arr[left];
            window.erase(arr[left]);
            left++;
        }

        currSum += arr[right];
        window.insert(arr[right]);

        if (right - left + 1 == k) {
            maxSum = max(currSum, maxSum);
        }
    }

    return maxSum;
}

int main() {
    // MAXIMUM AVERAGE SUBARRAY I
    vector<int> arrRange = {1, 12, -5, -6, 50, 3};
    int k = 4;
    double maxAvg = findMaxAverage(arrRange, k);
    cout << maxAvg << endl;

    // MAXIMUM SUM OF DISTINCT SUBARRAYS WITH LENGTH K
    vector<int> arr1 = {1, 5, 4, 2, 9, 9, 9};
    int k = 3;
    long long maxSubArr = maximumSubarraySum(arr1, k);
    cout << maxSubArr << endl;
}
