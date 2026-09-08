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
}
