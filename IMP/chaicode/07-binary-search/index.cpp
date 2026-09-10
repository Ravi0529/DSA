#include <iostream>
#include <vector>
#include <unordered_map>
#include <set>
#include <algorithm>
#include <unordered_set>
#include <string>
#include <deque>
#include <climits>
#include <stack>
#include <queue>
#include <numeric>

using namespace std;

// BINARY SEARCH (optimal) --> O(nlogn) time and O(1) space
int binarySearch(vector<int>& arr, int k) {
    int left = 0;
    int right = arr.size();

    while(left <= right) {
        int mid = left + (right - left) / 2;
        if(arr[mid] == k) return mid;
        else if(arr[mid] < k) left = mid + 1;
        else right = mid - 1;
    }

    return -1;
}

// KOKO EATING BANANAS (optimal) --> O(nlogm) time and O(1) space
int minEatingSpeed(vector<int>& piles, int h) {
    int low = 1;
    int high = 1;

    for(int pile : piles) {
        high = max(high, pile);
    }

    int ans = high;

    while(low <= high) {
        int mid = low + (high - low) / 2;
        long long hours = 0;

        for(int pile : piles) {
            hours += (pile - 1) / mid + 1;
        }

        if(hours <= h) {
            ans = mid;
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }

    return ans;
}

// SEARCH IN ROTATED SORTED ARRAY (optimal) --> O(logn) time and O(1) space
int search(vector<int>& arr, int target) {
    int low = 0;
    int high = arr.size() - 1;

    while(low <= high) {
        int mid = low + (high - low) / 2;

        if(arr[mid] == target) {
            return mid;
        }

        if(arr[mid] >= arr[low]) {
            if(arr[low] <= target && target <= arr[mid]) {
                high = mid - 1;
            } else {
                low = mid + 1;
            }
        } else {
            if(arr[mid] <= target && target <= arr[high]) {
                low = mid + 1;
            } else {
                high = mid - 1;
            }
        }
    }

    return -1;
}

// SEARCH INSERT POSITION (optimal) --> O(logn) time and O(1) space
int InsertSearch(vector<int>& arr, int target) {
    int low = 0;
    int high = arr.size() - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (arr[mid] == target) return mid;
        else if (arr[mid] < target) low = mid + 1;
        else high = mid - 1;
    }

    return low;
}

// PEAK INDEX IN A MOUNTAIN ARRAY (optimal) --> O(logn) time and O(1) space ----- (THIS IS A NON-SORTED ARRAY PROBLEM)
int peakIndex(vector<int>& arr) {
    int low = 0;
    int high = arr.size() - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (arr[mid] < arr[mid + 1]) low = mid + 1;
        else high = mid - 1; 
    }
    
    return low;
}

// MAXIMUM CANDIES ALLOCATED TO K CHILDREN (optimal) --> O(n log max) time and O(1) space ----- (THIS IS A NON-SORTED ARRAY PROBLEM)
int maxCandies(vector<int>& arr, int k) {
    int low = 1;
    int high = *max_element(arr.begin(), arr.end());
    int best = 0;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        long long currSum = 0;
        for (int val : arr) {
            currSum += val / mid;
        }

        if (currSum >= k) {
            best = mid;
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }

    return best;
}

// FIND MINIMUM IN ROTATED SORTED ARRAY (optimal) --> O(logn) time and O(1) space
int findMax(vector<int>& arr) {
    int low = 0;
    int high = arr.size() - 1;

    while (low < high) {
        int mid = low + (high - low) / 2;
        if (arr[mid] > arr[high]) low = mid + 1;
        else high = mid;
    }

    return arr[low];
}

// SEARCH IN A 2D MATRIX (optimal) --> O(log(m.n)) time and O(1) space
bool matrixSearch(vector<vector<int>>& matrix, int target) {
    int low = 0;
    int m = matrix.size();
    int n = matrix[0].size();
    int high = m * n - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;
        int val = matrix[mid / n][mid % n];

        if (val == target) return true;
        else if (val < target) low = mid + 1;
        else high = mid - 1;
    }

    return false;
}

// SPLIT ARRAY LARGEST SUM (optimal) --> O(n log summation) time and O(1) space
int splitArr(vector<int>& arr, int k) {
    int low = *max_element(arr.begin(), arr.end());
    int high = accumulate(arr.begin(), arr.end(), 0);

    long long ans = high;

    while (low <= high) {
        int mid = low + (high - low) / 2;
        long long currSum = 0;
        int subarrays = 1;

        for (int val : arr) {
            if (currSum + val > mid) {
                subarrays++;
                currSum = val;
            } else {
                currSum += val;
            }
        }

        if (subarrays <= k) {
            ans = mid;
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }
    return ans;
}

// KTH SMALLEST ELEMENT IN A SORTED MATRIX (optimal) --> O(n log max-min) time and O(1) space
int kthSmallest(vector<vector<int>>& matrix, int k) {
    int n = matrix.size();
    int low = matrix[0][0];
    int high = matrix[n - 1][n - 1];

    while (low < high) {
        int mid = low + (high - low) / 2;
        int count = 0;

        for (int i = 0; i < n; i++) {
            count += upper_bound(matrix[i].begin(), matrix[i].end(), mid) - matrix[i].begin();
        }

        if (count < k) {
            low = mid + 1;
        } else {
            high = mid;
        }
    }

    return low;
}

// CAPACITY TO SHIP PACKAGES WITHIN D DAYS (optimal) --> O(n log summation) time and O(1) space
int shipWithinDays(vector<int>& weights, int days) {
    int low = *max_element(weights.begin(), weights.end());
    int high = accumulate(weights.begin(), weights.end(), 0);

    while (low < high) {
        int mid = low + (high - low) / 2;
        

        if (getDays(weights, mid) <= days) {
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }

    return low;
}

int getDays(vector<int>& weights, int capacity) {
    int days = 1;
    int currentLoad = 0;

    for (int weight : weights) {
        if (currentLoad + weight > capacity) {
            days++;
            currentLoad = weight;
        } else {
            currentLoad += weight;
        }
    }

    return days;
}

int main() {
    // BINARY SEARCH
    vector<int> bs = {1, 2, 3, 4, 5, 6};
    int binarySearchIndex = binarySearch(bs, 5);
    cout << binarySearchIndex << endl;

    // KOKO EATING BANANAS
    vector<int> piles = {3, 6, 7, 11};
    int h = 8;
    int speed = minEatingSpeed(piles, h);
    cout << speed << endl;

    // SEARCH IN ROTATED SORTED ARRAY
    vector<int> arr = {4, 5, 6, 7, 0, 1, 2};
    int target = 0;
    int index = search(arr, target);
    cout << index << endl;

    // SEARCH INSERT POSITION
    vector<int> insertArr = {1, 3, 5, 6};
    int insertTarget = 5;
    int insertIndex = InsertSearch(insertArr, insertTarget);
    cout << insertIndex << endl;

    // PEAK INDEX IN A MOUNTAIN ARRAY
    vector<int> mountainArr = {0, 2, 1, 0};
    int peakIndexResult = peakIndex(mountainArr);
    cout << peakIndexResult << endl;

    // MAXIMUM CANDIES ALLOCATED TO K CHILDREN
    vector<int> candies = {5, 8, 6};
    int k = 3;
    int maxCandiesResult = maxCandies(candies, k);
    cout << maxCandiesResult << endl;

    // SEARCH IN A 2D MATRIX
    vector<vector<int>> matrix = {
        {1, 3, 5, 7},
        {10, 11, 16, 20},
        {23, 30, 34, 60}
    };
    int matrixTarget = 3;
    bool matrixSearchResult = matrixSearch(matrix, matrixTarget);
    cout << (matrixSearchResult ? "Found" : "Not Found") << endl;

    // SPLIT ARRAY LARGEST SUM
    vector<int> splitArrInput = {7, 2, 5, 10, 8};
    int splitK = 2;
    int splitArrResult = splitArr(splitArrInput, splitK);
    cout << splitArrResult << endl;

    // KTH SMALLEST ELEMENT IN A SORTED MATRIX
    vector<vector<int>> kthMatrix = {
        {1, 5, 9},
        {10, 11, 13},
        {12, 13, 15}
    };
    int kth = 8;
    int kthSmallestResult = kthSmallest(kthMatrix, kth);
    cout << kthSmallestResult << endl;

    // CAPACITY TO SHIP PACKAGES WITHIN D DAYS
    vector<int> shipWeights = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    int shipDays = 5;
    int shipCapacityResult = shipWithinDays(shipWeights, shipDays);
    cout << shipCapacityResult << endl;
}
