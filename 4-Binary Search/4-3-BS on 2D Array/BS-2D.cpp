#include <iostream>
#include <vector>
#include <climits>
using namespace std;

// 1 ---> Row with max 1's in 2-D array
// Time complexity: O(nlogm)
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

// 2 ---> Search in a 2-D sorted Matrix
// Time complexity: O(log(n*m))
// Space complexity: O(1)
bool searchMatrix(vector<vector<int>>& matrix, int target) {
    int n = matrix.size();
    int m = matrix[0].size();
    int low = 0, high = n * m - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        int row = mid / m;
        int col = mid % m;
        if (matrix[row][col] == target) return true;
        else if (matrix[row][col] < target) low = mid + 1;
        else high = mid - 1;
    }
    return false;
}

// 3.1 ---> Search a 2-D Matrix II
// Time complexity: O(nlogm)
// Space complexity: O(1)
int search(vector<int>& arr, int target) {
    int low = 0, high = arr.size() - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (arr[mid] == target) return mid;
        else if (arr[mid] < target) low = mid + 1;
        else high = mid - 1;
    }
    return -1;
}

bool searchMatrix1(vector<vector<int>>& matrix, int target) {
    int n = matrix.size();
    for (int i = 0; i < n; i++) {
        if (search(matrix[i], target) != -1) return true;
    }
    return false;
}

// 3.2 ---> Search a 2-D Matrix II (Optimized)
// Time complexity: O(n+m)
// Space complexity: O(1)
// Something new, try dry run for better understanding
bool searchMatrix2(vector<vector<int>>& matrix, int target) {
    int n = matrix.size();
    int m = matrix[0].size();
    int row = 0, col = m - 1;
    while (row < n && col >= 0) {
        if (matrix[row][col] == target) return true;
        else if (matrix[row][col] < target) row++;
        else col--; 
    }
    return false;
}

// 4 ---> Find the peak element in a 2-D array
// Time complexity: O(nlogm)
// Space complexity: O(1)
int findMaxIndex(vector<vector<int>>& mat, int n, int m, int col) {
    int maxVal = -1;
    int index = -1;
    for (int i = 0; i < n; i++) {
        if (mat[i][col] > maxVal) {
            maxVal = mat[i][col];
            index = i;
        }
    }
    return index;
}

vector<int> findPeakGrid(vector<vector<int>>& mat) {
    int n = mat.size();
    int m = mat[0].size();
    int low = 0, high = m - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        int maxRowIndex = findMaxIndex(mat, n, m, mid);
        int left = mid - 1 >= 0 ? mat[maxRowIndex][mid - 1] : -1;
        int right = mid + 1 < m ? mat[maxRowIndex][mid + 1] : -1;
        if (mat[maxRowIndex][mid] > left && mat[maxRowIndex][mid] > right) {
            return {maxRowIndex, mid};
        }
        else if (mat[maxRowIndex][mid] < left) {
            high = mid - 1;
        }
        else {
            low = mid + 1;
        }
    }
    return {-1,-1};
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

    // 2
    vector<vector<int>> matrix = {
        {1, 3, 5, 7},
        {10, 11, 16, 20},
        {23, 30, 34, 50},
        {60, 61, 63, 65}
    };
    cout << searchMatrix(matrix, 3) << endl; // true
    cout << searchMatrix(matrix, 100) << endl; // false

    // 3.1
    vector<vector<int>> matrix1 = {
        {1, 4, 7, 11},
        {2, 5, 8, 12},
        {3, 6, 9, 16},
        {10, 13, 14, 17}
    };
    cout << searchMatrix1(matrix1, 5) << endl; // true
    cout << searchMatrix1(matrix1, 20) << endl; // false

    // 3.2
    vector<vector<int>> matrix2 = {
        {1, 4, 7, 11},
        {2, 5, 8, 12},
        {3, 6, 9, 16},
        {10, 13, 14, 17}
    };
    cout << searchMatrix2(matrix2, 5) << endl; // true
    cout << searchMatrix2(matrix2, 20) << endl; // false

    // 4
    vector<vector<int>> mat = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9}
    };
    vector<int> peak = findPeakGrid(mat); // {2, 2}
}
