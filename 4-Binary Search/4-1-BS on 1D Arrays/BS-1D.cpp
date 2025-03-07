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

// 2 ---> Floor in a Sorted Array
// Eg:- if the array is {1,2,3,4,6,7,8,9} and the target is 5, then the floor of 5 is 4
// find the largest element in the array which is less than or equal to the target
// Time complexity: O(logn)
// Space complexity: O(1)
int floorSearch(vector<int>& nums, int target) {
    int left = 0, right = nums.size() - 1;
    int ans = -1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (nums[mid] == target) {
            return mid;
        }
        if (nums[mid] < target) {
            ans = mid;
            left = mid + 1;
        }
        else {
            right = mid - 1;
        }
    }
    return ans;
}

// write the no, 2, 3, 4 in book, and also go through the lower bound and upper bound problem from the video and write it down in the book

int main() {
    vector<int> nums = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    int target = 2;
    cout << binarySearch(nums, target) << endl;

    target = 10;
    cout << floorSearch(nums, target) << endl; // ans = 9
    return 0;
}
