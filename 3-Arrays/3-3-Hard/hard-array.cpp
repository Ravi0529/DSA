#include <iostream>
#include <vector>
using namespace std;

// 1 ---> Pascal Triangle problem
// Types of problems:
//  -- 1. Print the particular element of the triangle, given row and column
//  -- 2. Print the particular row of the triangle, given column
//  -- 3. Print the whole triangle in vector<vector<int>> form

// -- 1 ---> Optimal soln
// Time complexity: O(n)
// Space complexity: O(1)
int pascalTriangleElement(int n, int r) {
    long long ans = 1;
    for (int i = 0; i < r; i++) {
        ans = ans * (n - i);
        ans = ans / (i + 1);
    }
    return ans;
}

int main() {
    int row = 5, col = 3;
    cout << pascalTriangleElement(row - 1, col - 1) << endl;

    return 0;
}