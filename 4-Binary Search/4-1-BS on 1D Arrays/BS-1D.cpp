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

// 6.1 ---> First and Last Occurrences of the given target
// Time complexity: O(logn) * 2
// Space complexity: O(1)
int lowerBound(vector<int>& nums, int target) {
    int low = 0, high = nums.size() - 1;
    int ans = nums.size();
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (nums[mid] >= target) {
            ans = mid;
            high = mid - 1;
        }
        else {
            low = mid + 1;
        }
    }
    return ans;
}

int upperBound(vector<int>& nums, int target) {
    int low = 0, high = nums.size() - 1;
    int ans = nums.size();
    while (low <= high) {
        int mid = low + (high - low);
        if (nums[mid] > target) {
            ans = mid;
            high = mid - 1;
        }
        else {
            low = mid - 1;
        }
    }
    return ans;
}

vector<int> searchRange1(vector<int>& nums, int target) {
    int lb = lowerBound(nums, target);
    if (lb == nums.size() || nums[lb] != target) return {-1, -1};
    return {lb, upperBound(nums, target) - 1};
}

// 6.2 ---> First and Last Occurrences of the given target in a rotated sorted array
// Time complexity: O(logn)
// Space complexity: O(1)
int firstOccurrence(vector<int>& nums, int target) {
    int low = 0, high = nums.size() - 1;
    int first = -1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (nums[mid] == target) {
            first = mid;
            high = mid - 1;
        }
        else if (nums[mid] < target) {
            low = mid + 1;
        }
        else {
            high = mid - 1;
        }
    }
    return first;
}

int lastOccurrence(vector<int>& nums, int target) {
    int low = 0, high = nums.size() - 1;
    int last = -1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (nums[mid] == target) {
            last = mid;
            low = mid + 1;
        }
        else if (nums[mid] < target) {
            low = mid + 1;
        }
        else {
            high = mid - 1;
        }
    }
    return last;
}

vector<int> searchRange2(vector<int>& nums, int target) {
    int first = firstOccurrence(nums, target);
    if (first == -1) return {-1, -1};
    int last = lastOccurrence(nums, target);
    return {first, last};
}

// 7 ---> Count Occurrences of the given target
// Time complexity: O(logn)
// Space complexity: O(1)
int firstOccurrence(vector<int>& arr, int target) {
    int n = arr.size();
    int low = 0, high = n - 1;
    int first = -1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (arr[mid] == target) {
            first = mid;
            high = mid - 1;
        }
        else if (arr[mid] < target) {
            low = mid + 1;
        }
        else {
            high = mid - 1;
        }
    }
    return first;
}

int lastOccurrence(vector<int>& arr, int target) {
    int n = arr.size();
    int low = 0, high = n - 1;
    int last = -1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (arr[mid] == target) {
            last = mid;
            low = mid + 1;
        }
        else if (arr[mid] < target) {
            low = mid + 1;
        }
        else {
            high = mid - 1;
        }
    }
    return last;
}

int countFreq(vector<int>& arr, int target) {
    int first = firstOccurrence(arr, target);
    if (first == -1) return 0;
    int last = lastOccurrence(arr, target);
    return (last - first) + 1;
}

// 8 ---> Search for the target from the rotated sorted array
// Time complexity: O(logn)
// Space complexity: O(1)
int searchRotated1(vector<int>& nums, int target) {
    int low = 0, high = nums.size() - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (nums[mid] == target) return mid;
        if (nums[mid] >= nums[low]) {
            if (nums[low] <= target && target <= nums[mid]) {
                high = mid - 1;
            }
            else {
                low = mid + 1;
            }
        }
        else {
            if (nums[mid] <= target && target <= nums[high]) {
                low = mid + 1;
            }
            else {
                high = mid - 1;
            }
        }
    }
    return -1;
}

// 9 ---> Search for the target from the rotated sorted array (here there are no distinct values in the array)
// Time complexity: O(logn)
// Space complexity: O(1)
bool search(vector<int>& nums, int target) {
    int low = 0, high = nums.size() - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (nums[mid] == target) return true;
        if (nums[low] == nums[mid] && nums[mid] == nums[high]) { // this is kinda edge case, Eg.: {3,1,2,3,3,3,3}
            low++;
            high--;
            continue;
        }
        if (nums[mid] >= nums[low]) {
            if (nums[low] <= target && target <= nums[mid]) {
                high = mid - 1;
            }
            else {
                low = mid + 1;
            }
        }
        else {
            if (nums[mid] <= target && target <= nums[high]) {
                low = mid + 1;
            }
            else {
                high = mid - 1;
            }
        }
    }
    return false;
}

// 10 ---> Find minimum in the rotated array
// Time complexity: O(logn)
// Space complexity: O(1)
int findMin(vector<int>& nums) {
    int low = 0, high = nums.size() - 1;
    int ans = INT_MAX;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (nums[low] <= nums[mid]) {
            ans = min(ans, nums[low]);
            low = mid + 1;
        }
        else {
            ans = min(ans, nums[mid]);
            high = mid - 1;
        }
    }
    return ans;
}

// 11 ---> Find Kth rotation in the rotated array
// Time complexity: O(logn)
// Space complexity: O(1)
// same as 10, just return the index of the minimum element
int findKRotation(vector<int> &arr) {
    int low = 0, high = arr.size() - 1;
    int ans = INT_MAX;
    int index = -1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (arr[low] <= arr[mid]) {
            if (arr[low] < ans) {
                ans = arr[low];
                index = low;
            }
            low = mid + 1;
        }
        else {
            if (arr[mid] < ans) {
                ans = arr[mid];
                index = mid;
            }
            high = mid - 1;
        }
    }
    return index;
}

// 12 ---> Find single element in the sorted array
// Time complexity: O(logn)
// Space complexity: O(1)
int singleNonDuplicate(vector<int>& nums) {
    int n = nums.size();
    if (n == 1) return nums[0];
    if (nums[0] != nums[1]) return nums[0];
    if (nums[n - 1] != nums[n - 2]) return nums[n - 1];
    int low = 1, high = n - 2;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (nums[mid] != nums[mid - 1] && nums[mid] != nums[mid + 1]) return nums[mid];
        if ((nums[mid] == nums[mid - 1] && ((mid - 1) % 2 == 0)) || (nums[mid] == nums[mid + 1] && ((mid - 1) % 2 == 1))) {
            low = mid + 1;
        }
        else {
            high = mid - 1;
        }
    }
    return -1;
}

// 13 ---> Find Peak element
// Time complexity: O(logn)
// Space complexity: O(1)
int findPeakElement(vector<int>& nums) {
    int n = nums.size();
    int low = 1, high = n - 2;
    int index = -1;
    if (n == 1) return 0;
    if (nums[0] > nums[1]) return 0;
    if (nums[n - 1] > nums[n - 2]) return n - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (nums[mid] > nums[mid - 1] && nums[mid] > nums[mid + 1]) return mid;
        if (nums[mid] > nums[mid - 1] && nums[mid] < nums[mid + 1]) {
            low = mid + 1;
        }
        else {
            high = mid - 1;
        }
    }
    return index;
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

    // 6.1
    target = 5;
    vector<int> range = searchRange1(nums, target);
    cout << "First and Last Occurrences: [" << range[0] << ", " << range[1] << "]" << endl;

    // 6.2
    target = 5;
    range = searchRange2(nums, target);
    cout << "First and Last Occurrences: [" << range[0] << ", " << range[1] << "]" << endl;

    // 7
    target = 5;
    cout << "Count of Occurrences: " << countFreq(nums, target) << endl;

    // 8
    target = 5;
    cout << "Index: " << searchRotated1(nums, target) << endl; // ans = 4

    // 9
    target = 5;
    cout << "Found: " << search(nums, target) << endl;

    // 10
    cout << "Minimum: " << findMin(nums) << endl; // ans = 1

    // 11
    cout << "Kth Rotation: " << findKRotation(nums) << endl; // ans = 0

    // 12
    vector<int> arr = {1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6};
    cout << singleNonDuplicate(arr) << endl; // ans = 6

    // 13
    cout << "Peak Element: " << findPeakElement(nums) << endl; // ans = 5

    return 0;
}
