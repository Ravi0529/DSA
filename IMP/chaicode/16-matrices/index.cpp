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

// SET MATRIX ZEROES (optimal) --> O(r.c) time and O(1) space
void setZeroes(vector<vector<int>>& matrix) {
    int n = matrix.size();
    int m = matrix[0].size();

    bool firstRowZero = false;
    bool firstColZero = false;

    for (int c = 0; c < m; c++) {
        if (matrix[c][0] == 0) {
            firstColZero = true;
            break;
        }
    }

    for (int r = 0; r < n; r++) {
        if (matrix[r][0] == 0) {
            firstRowZero = true;
            break;
        }
    }

    for (int r = 1; r < n; r++) {
        for (int c = 1; c < m; c++) {
            if (matrix[r][c] == 0) {
                matrix[r][0] = 0;
                matrix[0][c] = 0;
            }
        }
    }

    for (int r = 1; r < n; r++) {
        for (int c = 1; c < m; c++) {
            if (matrix[r][0] == 0 || matrix[0][c] == 0) {
                matrix[r][c] = 0;
            }
        }
    }

    if (firstRowZero) {
        for (int c = 0; c < m; c++) {
            matrix[0][c] = 0;
        }
    }

    if (firstColZero) {
        for (int r = 0; r < n; r++) {
            matrix[r][0] = 0;
        }
    }
}

// ISLAND PERIMETER (optimal) --> O(n^2) time and O(1) space
int islandPerimeter(vector<vector<int>>& grid) {
    int cells = 0;
    int shared = 0;

    int m = grid.size();
    int n = grid[0].size();

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (grid[i][j] == 1) {
                cells++;

                if (i > 0 && grid[i - 1][j] == 1) {
                    shared++;
                }

                if (j > 0 && grid[i][j - 1] == 1) {
                    shared++;
                }
            }
        }
    }

    return 4 * cells - 2 * shared;
}

// FIND MISSING AND REPEATED VALUES (optimal) --> O(n^2) time and O(1) space
vector<int> findMissingAndRepeatedValues(vector<vector<int>>& grid) {
    int n = grid.size();
    int m = n * n;

    long long expectedSum = 1LL * m * (m + 1) / 2;
    long long expectedSqSum = 1LL * m * (m + 1) * (2 * m + 1) / 6;

    long long actualSum = 0;
    long long actualSqSum = 0;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            long long x = grid[i][j];

            actualSum += x;
            actualSqSum += x * x;
        }
    }

    long long sumDiff = actualSum - expectedSum;

    long long plus = (actualSqSum - expectedSqSum) / sumDiff;

    long long repeated = (sumDiff + plus) / 2;

    long long missing = plus - repeated;

    return {(int)repeated, (int)missing};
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

    // SET MATRIX ZEROES
    vector<vector<int>> zeroMatrix = {
        {1, 2, 3},
        {4, 0, 6},
        {7, 8, 9}
    };
    setZeroes(zeroMatrix);
    for (const auto& row : zeroMatrix) {
        for (int val : row) {
            cout << val << " ";
        }
        cout << endl;
    }

    // ISLAND PERIMETER
    vector<vector<int>> islandGrid = {
        {0, 1, 0, 0},
        {1, 1, 1, 0},
        {0, 1, 0, 0},
        {1, 1, 0, 0}
    };
    int perimeter = islandPerimeter(islandGrid);
    cout << "Island Perimeter: " << perimeter << endl;

    // FIND MISSING AND REPEATED VALUES
    vector<vector<int>> missingRepeatedGrid = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 8} // 8 is repeated, and 9 is missing
    };
    vector<int> missingRepeatedResult = findMissingAndRepeatedValues(missingRepeatedGrid);
    cout << "Repeated: " << missingRepeatedResult[0] << ", Missing: " << missingRepeatedResult[1] << endl;
}
