#include <iostream>
#include <vector>
using namespace std;

// Binary Search is only applicable for the sorted arrays

// Lower bound
// Time complexity: O(logn)
// Space complexity: O(1)
int lowerBound (vector<int>& nums, int target) {
    int low = 0, high = nums.size() - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (nums[mid] >= target) {
            high = mid - 1;
        }
        else {
            low = mid + 1;
        }
    }
    return low;
}

// Upper bound
// Time complexity: O(logn)
// Space complexity: O(1)
int upperBound (vector<int>& nums, int target) {
    int low = 0, high = nums.size() - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (nums[mid] <= target) {
            low = mid + 1;
        }
        else {
            high = mid - 1;
        }
    }
    return low - 1;
}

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

// 3 ---> Ceil the Floor
// Eg:- if the array is {1,2,3,4,6,7,8,9} and the target is 5, then the floor of 5 is 4 and ceil of 5 is 6
// Expected output: {floor, ceil} = {4, 6}
// Time complexity: O(n) - coz this maybe an unsorted array
// Space complexity: O(1)
vector<int> floorCeilSearch(vector<int>& nums, int target) {
    int left = 0, right = nums.size() - 1;
    int floor = -1, ceil = -1;
    for (auto iter: nums) {
        if (iter <= target) floor = max(floor, iter);
        if (iter >= target) ceil = (ceil == -1) ? iter : min(floor, iter);
    }
    return {floor, ceil};
}

// 4 ---> Search Insert Position
// Time complexity: O(logn)
// Space complexity: O(1)
int searchInsert(vector<int>& nums, int target) {
    int low = 0, high = nums.size() - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (nums[mid] == target) return mid;
        if (nums[mid] < target) low = mid + 1;
        else high = mid - 1;
    }
    return low;
}

// 5 ---> Floor and Ceil of a sorted array
// Time complexity: O(logn)
// Space complexity: O(1)
pair<int, int> getFloorAndCeil(vector<int> &a, int n, int x) {
	int low = 0, high = n - 1;
	int floor = -1, ceil = -1;
	int mid;
	while (low <= high) {
		mid = low + (high - low) / 2;
		if (a[mid] <= x) {
			floor = a[mid];
			low = mid + 1;
		} else {
			high = mid - 1;
		}
	}
	low = 0, high = n - 1;
	while (low <= high) {
		mid = low + (high - low) / 2;
		if (a[mid] >= x) {
			ceil = a[mid];
			high = mid - 1;
		} else {
			low = mid + 1;
		}
	}
	return {floor, ceil};
}

int main() {
    vector<int> nums = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    // 1
    int target = 2;
    cout << binarySearch(nums, target) << endl;

    // 2
    target = 10;
    cout << floorSearch(nums, target) << endl; // ans = 9

    // 3
    target = 5;
    vector<int> ans = floorCeilSearch(nums, target);

    // 4
    target = 5;
    cout << searchInsert(nums, target) << endl; // ans = 4

    // 5
    target = 4;
    pair<int, int> floorAndCeil = getFloorAndCeil(nums, nums.size(), target);
    cout << "Floor: " << floorAndCeil.first << ", Ceil: " << floorAndCeil.second << endl;

    return 0;
}
