#include <iostream>
#include <vector>
using namespace std;

// Binary Search is only applicable for the sorted arrays

// 1 ---> Binary search to find X in the sorted array
// Time complexity: O(logn)
// Space complexity: O(1)

int binarySearch(vector<int>& nums, int target) {
    int left = 0, right = nums.size() - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (nums[mid] == target) {
            return mid;
        }
        if (nums[mid] < target) {
            left = mid + 1;
        }
        else {
            right = mid - 1;
        }
    }
    return -1;
}

int main() {
    vector<int> nums = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    int target = 2;
    cout << binarySearch(nums, target) << endl;
    return 0;
}
