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
 
int main() {
    // KTH LARGEST ELEMENT IN AN ARRAY
    vector<int> arr = {3, 2, 1, 5, 6, 4};
    int k = 2;

    cout << "Kth largest element (brute force): " << findKthLargest(arr, k) << endl;

    cout << "Kth largest element (optimal): " << findKthLargestOptimal(arr, k) << endl;
}
