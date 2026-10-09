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
#include <numeric>

using namespace std;

// PASCAL TRIANGLE (optimal) --> O(n^2) time and space
vector<int> generateRow(int row) {
    long long ans = 1;
    vector<int> ansRow;
    ansRow.push_back(ans);

    for (int col = 1; col < row; col++) {
        ans = ans * (row - col);
        ans = ans / col;                  // This calculates --> next = curr * (row - col) / col
        ansRow.push_back(ans);
    }

    return ansRow;
}

vector<vector<int>> generate(int numRows) {
    vector<vector<int>> ans;

    for (int i = 1; i <= numRows; i++) {
        ans.push_back(generateRow(i));
    }

    return ans;
}

// CLIMBING STAIRS (optimal) --> O(n) time ans space
int climbingStairs(int n) {
    vector<int> dp(n + 1);

    dp[0] = 1;
    dp[1] = 1;

    for (int i = 2; i <= n; i++) {
        dp[i] = dp[i - 1] + dp[i - 2];
    }

    return dp[n];
}

int main() {
    // PASCAL TRIANGLE
    int numRows = 5;
    vector<vector<int>> pascalTriangle = generate(numRows);
    cout << "Pascal's Triangle with " << numRows << " rows:" << endl;
    for (const auto& row : pascalTriangle) {
        for (int num : row) {
            cout << num << " ";
        }
        cout << endl;
    }

    // CLIMBING STAIRS
    int n = 5;
    int ways = climbingStairs(n);
    cout << "Number of ways to climb " << n << " stairs: " << ways << endl;
}
