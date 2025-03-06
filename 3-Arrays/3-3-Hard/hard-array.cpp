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

// -- 2 ---> Optimal soln
// Time complexity: O(n)
// Space complexity: O(1)
void pascalTriangleRow(int n) {
    long long ans = 1;
    cout << ans << " ";
    for (int i = 1; i < n; i++) {
        ans = ans * (n - i);
        ans = ans / i;
        cout << ans << " ";
    }
}

// -- 3 ---> Optimal soln
// Time complexity: O(n^2)
// Space complexity: O(n^2) // because it is stated in the problem that the solution should be in vector<vector<int>> form, so just try to optimize the Time complexity, not the space complexity
vector<int> generateRow(int row) {
    vector<int> ansRow;
    long long ans = 1;
    ansRow.push_back(ans);
    for (int col = 1; col < row; col++) {
        ans = ans * (row - col);
        ans = ans / col;
        ansRow.push_back(ans);
    }
    return ansRow;
}

vector<vector<int>> pascalTriangle(int n) {
    vector<vector<int>> ans;
    for (int i = 1; i <= n; i++) {
        ans.push_back(generateRow(i));
    }
    return ans;
}

int main() {
    int row = 5, col = 3;
    cout << pascalTriangleElement(row - 1, col - 1) << endl;

    pascalTriangleRow(row);

    vector<vector<int>> triangle = pascalTriangle(row);
    for (auto iter: triangle) {
        for (auto jter: iter) {
            cout << jter << " ";
        }
        cout << endl;
    }

    return 0;
}
