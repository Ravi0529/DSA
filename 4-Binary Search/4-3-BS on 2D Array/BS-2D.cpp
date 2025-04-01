#include <iostream>
#include <vector>
#include <climits>
using namespace std;

// 1 ---> Row with max 1's in 2-D array
// Time complexity: O(nlogn)
// Space complexity: O(1)
int firstOccurance(vector<int> &arr, int target) {
    int low = 0, high = arr.size() - 1;
    int first = -1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (arr[mid] == target) {
            first = mid;
            high = mid - 1;
        }
        else if (arr[mid] < target) low = mid + 1;
        else high = mid - 1;
    }
    return first;
}

int rowWithMax1s(vector<vector<int>> &arr) {
    int n = arr.size();
    int m = arr[0].size();
    int countMax = 0, index = -1;
    for (int i = 0; i < n; i++) {
        int firstIndex = firstOccurance(arr[i], 1);
        if (firstIndex != -1) {
            int foundOne = m - firstIndex;
            if (foundOne > countMax) {
                countMax = foundOne;
                index = i;
            }
        }
    }
    return index;
}

int main() {
    // 1
    vector<vector<int>> arr = {
        {0, 0, 0, 1},
        {0, 0, 1, 1},
        {0, 1, 1, 1},
        {1, 1, 1, 1}
    };
    cout << rowWithMax1s(arr) << endl; // 3
}
