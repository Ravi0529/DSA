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
#include <array>

using namespace std;

// SPIRAL MATRIX (optimal) --> O(n^2) time and O(1) space
vector<int> spiralOrder(vector<vector<int>>& matrix) {
    int n = matrix.size();
    int m = matrix[0].size();

    int left = 0, right = m - 1;
    int top = 0, bottom = n - 1;

    vector<int> ans;

    while (top <= bottom && left <= right) {
        for (int i = left; i <= right; i++) {
            ans.push_back(matrix[top][i]);
        }
        top++;

        for (int i = top; i <= bottom; i++) {
            ans.push_back(matrix[i][right]);
        }
        right--;

        if (top <= bottom) {
            for (int i = right; i >= left; i--) {
                ans.push_back(matrix[bottom][i]);
            }
            bottom--;
        }

        if (left <= right) {
            for (int i = bottom; i >= top; i--) {
                ans.push_back(matrix[i][left]);
            }
            left++;
        }
    }

    return ans;
}

// ROTATE IMAGE (optimal) --> O(n^2) time and O(1) space
void rotate1(vector<vector<int>>& matrix) {
    int n = matrix.size();

    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            swap(matrix[i][j], matrix[j][i]);
        }
    }

    for (int i = 0; i < n; i++) {
        reverse(matrix[i].begin(), matrix[i].end());
    }
}

// OR
void rotate2(vector<vector<int>>& matrix) {
    int n = matrix.size();

    for (int layer = 0; layer < n / 2; layer++) {
        for (int i = layer; i < n - 1 - layer; i++) {
            // save top
            int top = matrix[layer][i];

            // left -> top
            matrix[layer][i] = matrix[n - 1 - i][layer];

            // bottom -> left
            matrix[n - 1 - i][layer] = matrix[n - 1 - layer][n - 1 - i];

            // right -> bottom
            matrix[n - 1 - layer][n - 1 - i] = matrix[i][n - 1 - layer];

            // top -> right
            matrix[i][n - 1 - layer] = top;
        }
    }
}

int main() {
    // SPIRAL MATRIX
    vector<vector<int>> spiralMatrix = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9}
    };
    vector<int> result = spiralOrder(spiralMatrix);
    for (int val : result) {
        cout << val << " ";
    }
    cout << endl;

    // ROTATE IMAGE
    vector<vector<int>> rotateMatrix = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9}
    };
    rotate1(rotateMatrix);
    for (const auto& row : rotateMatrix) {
        for (int val : row) {
            cout << val << " ";
        }
        cout << endl;
    }
}
