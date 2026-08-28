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
using namespace std;

// KTH LARGEST ELEMENT IN AN ARRAY (brute force) --> O(nlogn) time and O(1) space
int findKthLargest(vector<int>& arr, int k) {
    int n = arr.size();
    sort(arr.begin(), arr.end());
    return arr[n - k];
}

// KTH LARGEST ELEMENT IN AN ARRAY (optimal) --> O(nlogk) time and O(k) space
int findKthLargestOptimal(vector<int>& arr, int k) {
    priority_queue<int, vector<int>, greater<int>> minHeap;

    for (int x : arr) {
        if (minHeap.size() < k) {
            minHeap.push(x);
        } else if (x > minHeap.top()) {
            minHeap.pop();
            minHeap.push(x);
        }
    }

    return minHeap.top();
}

// K CLOSEST POINTS TO ORIGIN (optimal (USING HEAP)) --> O(nlogk) time and O(k) space
vector<vector<int>> kClosest(vector<vector<int>>& points, int k) {
    priority_queue<pair<int, vector<int>>> maxHeap;

    for (const auto& point : points) {
        int distSquared = point[0] * point[0] + point[1] * point[1];

        if (maxHeap.size() < k) {
            maxHeap.push({distSquared, point});
        } else if (distSquared < maxHeap.top().first) {
            maxHeap.pop();
            maxHeap.push({distSquared, point});
        }
    }

    vector<vector<int>> result;
    while (!maxHeap.empty()) {
        result.push_back(maxHeap.top().second);
        maxHeap.pop();
    }

    return result;
}

// K CLOSEST POINTS TO ORIGIN (optimal) --> O(n) time avg, can go upto O(n^2) and O(1) space (kinda cheat code)
vector<vector<int>> kClosestCheatCode(vector<vector<int>>& points, int k) {
    nth_element(points.begin(), points.begin() + k, points.end(), [](const vector<int>& a, const vector<int>& b) {
        return (a[0] * a[0] + a[1] * a[1]) < (b[0] * b[0] + b[1] * b[1]);
    });

    return vector<vector<int>> (points.begin(), points.begin() + k);
}

int main() {
    // KTH LARGEST ELEMENT IN AN ARRAY
    vector<int> arr = {3, 2, 1, 5, 6, 4};
    int k = 2;

    cout << "Kth largest element (brute force): " << findKthLargest(arr, k) << endl;

    cout << "Kth largest element (optimal): " << findKthLargestOptimal(arr, k) << endl;

    // K CLOSEST POINTS TO ORIGIN
    vector<vector<int>> points = {{3, 3}, {5, -1}, {-2, 4}};
    int kPoints = 2;

    vector<vector<int>> closestPoints = kClosest(points, kPoints);
    cout << "K closest points to origin:" << endl;
    for (const auto& point : closestPoints) {
        cout << "[" << point[0] << ", " << point[1] << "]" << endl;
    }

    vector<vector<int>> closestPointsCheatCode = kClosestCheatCode(points, kPoints);
    cout << "K closest points to origin (cheat code):" << endl;

    for (const auto& point : closestPointsCheatCode) {
        cout << "[" << point[0] << ", " << point[1] << "]" << endl;
    }
}
