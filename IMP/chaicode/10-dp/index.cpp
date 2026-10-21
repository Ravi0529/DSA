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

// COMBINATION SUM 4 (DICE COMBINATION -> optimal) --> approx O(n^2) time and O(n) space
int combinationSum4(vector<int>& nums, int target) {
    vector<int> dp(target + 1, 0);

    dp[0] = 1;

    for (int i = 1; i <= target; i++) {
        long long ways = 0;

        for (int num : nums) {
            if (num <= i) {
                ways += dp[i - num];
            }
        }

        dp[i] = ways;
    }

    return dp[target];
}

// 2nd way of writing using MOD
int combinationSum4newWay(vector<int>& nums, int target) {
    const long long MOD = 1e9 + 7;

    vector<long long> dp(target + 1, 0);

    dp[0] = 1;

    for (int i = 1; i <= target; i++) {
        for (int num : nums) {
            if (num <= i) {
                dp[i] = (dp[i] + dp[i - num]) % MOD;
            }
        }
    }

    return dp[target];
}

// MAXIMUM SUBARRAY (optimal) --> O(n) time and O(1) space --> (KADANE'S ALGO)
int maxSubArr(vector<int>& nums) {
    int n = nums.size();

    int curr = nums[0];
    int best = nums[0];

    for (int i = 1; i < n; i++) {
        curr = max(nums[i], curr + nums[i]);
        best = max(best, curr);
    }

    return best;
}

// HOUSE ROBBER (optimal) --> O(n) time and space
int houseRobber(vector<int>& nums) {
    int n = nums.size();

    if (n == 1) {
        return nums[0];
    }

    vector<int> dp(n, 0);

    dp[0] = nums[0];
    dp[1] = max(nums[0], nums[1]);

    for (int i = 2; i < n; i++) {
        dp[i] = max(dp[i - 1], dp[i - 2] + nums[i]);
    }

    return dp[n - 1];
}

// COIN CHANGE (optimal) --> O(n * amount) time and O(amount) space
int coinChange(vector<int>& coins, int amount) {
    vector<int> dp(amount + 1, INT_MAX);

    dp[0] = 0;

    for (int i = 1; i <= amount; i++) {
        for (int coin : coins) {
            if (i - coin >= 0 && dp[i - coin] != INT_MAX) {
                dp[i] = min(dp[i], dp[i - coin] + 1);
            }
        }
    }

    return dp[amount] > amount ? -1 : dp[amount];
}

// LONGEST COMMON SUBSEQUENCE (optimal) --> O(n * m) time and space
int longestCommonSubsequence(string text1, string text2) {
    int n = text1.size();
    int m = text2.size();

    vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (text1[i - 1] == text2[j - 1]) {
                dp[i][j] = 1 + dp[i - 1][j - 1];
            } else {
                dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
            }
        }
    }

    return dp[n][m];
}

// EDIT DISTANCE (optimal) --> O(n^2) time and space
int minDistance(string word1, string word2) {
    int n = word1.length();
    int m = word2.length();

    vector<vector<int>> dp(n + 1, vector<int> (m + 1, 0));

    for (int i = 0; i <= n; i++) {
        dp[i][0] = 0;
    }

    for (int j = 0; j <= m; j++) {
        dp[0][j] = 0;
    }

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (word1[i - 1] == word2[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1];
            } else {
                dp[i][j] = 1 + min({
                    dp[i - 1][j - 1],
                    dp[i - 1][j],
                    dp[i][j - 1]
                });
            }
        }
    }

    return dp[n][m];
}

// COUNTING BITS (optimal) --> O(n) time and space
vector<int> countingBits(int n) {
    vector<int> dp(n + 1, 0);

    for (int i = 1; i <= n; i++) {
        dp[i] = dp[i >> 1] + (i & 1);
    }

    return dp;
}

// DECODE WAYS (optimal) --> O(n) time and space
int numDecodings(string s) {
    int n = s.size();
    if (n == 0 || s[0] == '0') return 0;

    vector<int> dp(n + 1, 0);
    dp[0] = 1; // Base case: empty string
    dp[1] = 1; // Base case: first character is valid

    for (int i = 2; i <= n; i++) {
        int oneDigit = stoi(s.substr(i - 1, 1));
        int twoDigits = stoi(s.substr(i - 2, 2));

        if (oneDigit >= 1) {
            dp[i] += dp[i - 1];
        }
        if (twoDigits >= 10 && twoDigits <= 26) {
            dp[i] += dp[i - 2];
        }
    }

    return dp[n];
}

// OR
int numDecoding2(string s) {
    if (s.empty()) return 0;

    int n = s.length();
    vector<int> dp(n + 1, 0);
    dp[0] = 1;

    for (int i = 1; i <= n; i++) {
        if (s[i - 1] != '0') {
            dp[i] += dp[i - 1];
        }
        if (i >= 2) {
            int twoDigit = stoi(s.substr(i - 2, 2));
            if (twoDigit >= 10 && twoDigit <= 26) {
                dp[i] += dp[i - 2];
            }
        }
    }
    return dp[n];
}

// UNIQUE PATHS (optimal) --> O(m * n) time and space
int uniquePaths(int m, int n) {
    if (m == 0 || n == 0) return 0;

    vector<vector<int>> dp(m, vector<int>(n, 1));

    for (int i = 1; i < m; i++) {
        dp[i][0] = 1;
    }

    for (int j = 1; j < n; j++) {
        dp[0][j] = 1;
    }

    for (int i = 1; i < m; i++) {
        for (int j = 1; j < n; j++) {
            dp[i][j] = dp[i - 1][j] + dp[i][j - 1];
        }
    }

    return dp[m - 1][n - 1];
}

// MAXIMUM SQUARES (optimal) --> O(n * m) time and space
int maximalSquare(vector<vector<char>>& matrix) {
    if (matrix.empty() || matrix[0].empty()) return 0;

    int rows = matrix.size();
    int cols = matrix[0].size();
    vector<vector<int>> dp(rows, vector<int>(cols, 0));
    int maxSide = 0;

    for (int i = 0; i < rows; i++) {
        dp[i][0] = matrix[i][0] - '0';
        maxSide = max(maxSide, dp[i][0]);
    }

    for (int j = 0; j < cols; j++) {
        dp[0][j] = matrix[0][j] - '0';
        maxSide = max(maxSide, dp[0][j]);
    }

    for (int i = 1; i < rows; i++) {
        for (int j = 1; j < cols; j++) {
            if (matrix[i][j] == '0') {
                dp[i][j] = 0;
            } else {
                dp[i][j] = min({dp[i - 1][j], dp[i][j - 1], dp[i - 1][j - 1]}) + 1;
            }
            maxSide = max(maxSide, dp[i][j]);
        }
    }

    return maxSide * maxSide;
}

// LONGEST INCREASING SUBSEQUENCE (optimal) --> O(n^2) time and O(n) space
int lengthOfLIS(vector<int>& nums) {
    if (nums.empty()) return 0;

    int n = nums.size();
    vector<int> dp(n, 1);
    int maxLength = 1;

    for (int i = 1; i < n; i++) {
        for (int j = 0; j < i; j++) {
            if (nums[i] > nums[j]) {
                dp[i] = max(dp[i], dp[j] + 1);
            }
        }
        maxLength = max(maxLength, dp[i]);
    }

    return maxLength;
}

// WORD BREAK (optimal) --> O(n^3) time and O(n) space
bool wordBreak(string s, vector<string>& wordDict) {
    unordered_set<string> wordSet(wordDict.begin(), wordDict.end());
    int n = s.size();
    vector<bool> dp(n + 1, false);
    dp[0] = true;

    for (int i = 1; i <= n; i++) {
        for (int j = 0; j < i; j++) {
            if (dp[j] && wordSet.count(s.substr(j, i - j))) {
                dp[i] = true;
                break;
            }
        }
    }

    return dp[n];
}

// MAXIMUM PROFIT IN JOB SCHEDULING (optimal) --> O(n log n) time and O(n) space
int jobScheduling(vector<int>& startTime, vector<int>& endTime, vector<int>& profit) {
    int n = startTime.size();
    vector<array<int, 3>> jobs;

    for (int i = 0; i < n; i++) {
        jobs.push_back({startTime[i], endTime[i], profit[i]});
    }

    sort(jobs.begin(), jobs.end(), [](const auto& a, const auto& b) {
        return a[1] < b[1];
    });

    vector<int> dp(n, 0);

    for (int i = 0; i < n; i++) {
        int start = jobs[i][0];
        int currentProfit = jobs[i][2];

        int left = 0;
        int right = i - 1;
        int p = -1;

        while (left <= right) {
            int mid = left + (right - left) / 2;

            if (jobs[mid][1] <= start) {
                p = mid;
                left = mid + 1;
            } else {
                right = mid - 1;
            }
        }

        int skip = (i > 0) ? dp[i - 1]: 0;

        int take = currentProfit;

        if (p != -1) {
            take += dp[p];
        }

        dp[i] = max(skip, take);
    }

    return dp[n - 1];
}

// PAINT HOUSE (optimal) --> O(n) time and space
int paintHouse(vector<vector<int>>& costs) {
    int n = costs.size();

    vector<vector<int>> dp(n, vector<int>(3, 0));

    dp[0] = costs[0];

    for (int i = 1; i < n; i++) {
        dp[i][0] = costs[i][0] + min(dp[i - 1][1], dp[i - 1][2]);

        dp[i][1] = costs[i][1] + min(dp[i - 1][0], dp[i - 1][2]);

        dp[i][2] = costs[i][2] + min(dp[i - 1][0], dp[i - 1][1]);
    }

    return min({dp[n - 1][0], dp[n - 1][1], dp[n - 1][2]});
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

    // COMBINATION SUM 4
    vector<int> nums = {1, 2, 3};
    int target = 4;
    int combinationWays = combinationSum4(nums, target);
    cout << "Number of combinations to reach target " << target << ": " << combinationWays << endl;

    // MAXIMUM SUBARRAY
    vector<int> arr = {-2, 1, -3, 4, -1, 2, 1, -5, 4};
    int maxSum = maxSubArr(arr);
    cout << "Maximum subarray sum: " << maxSum << endl;

    // HOUSE ROBBER
    vector<int> houses = {2, 7, 9, 3, 1};
    int maxRobbedAmount = houseRobber(houses);
    cout << "Maximum amount that can be robbed: " << maxRobbedAmount << endl;

    // COIN CHANGE
    vector<int> coins = {1, 2, 5};
    int amount = 11;
    int minCoins = coinChange(coins, amount);
    cout << "Minimum number of coins to make amount " << amount << ": " << minCoins << endl;

    // LONGEST COMMON SUBSEQUENCE
    string text1 = "abcde";
    string text2 = "ace";
    int lcsLength = longestCommonSubsequence(text1, text2);
    cout << "Length of longest common subsequence between \"" << text1 << "\" and \"" << text2 << "\": " << lcsLength << endl;

    // EDIT DISTANCE
    string word1 = "horse";
    string word2 = "ros";
    int editDistance = minDistance(word1, word2);
    cout << "Minimum edit distance between \"" << word1 << "\" and \"" << word2 << "\": " << editDistance << endl;

    // COUNTING BITS
    int countBitsNum = 5;
    vector<int> bitCounts = countingBits(countBitsNum);
    cout << "Counting bits for numbers from 0 to " << countBitsNum << ": ";
    for (int count : bitCounts) {
        cout << count << " ";
    }
    cout << endl;

    // DECODE WAYS
    string decodeString = "226";
    int decodeWays = numDecodings(decodeString);
    cout << "Number of ways to decode \"" << decodeString << "\": " << decodeWays << endl;

    // UNIQUE PATHS
    int m = 3, n2 = 7;
    int uniquePathsCount = uniquePaths(m, n2);
    cout << "Number of unique paths in a " << m << "x" << n2 << " grid: " << uniquePathsCount << endl;

    // MAXIMUM SQUARES
    vector<vector<char>> matrix = {
        {'1', '0', '1', '0', '0'},
        {'1', '0', '1', '1', '1'},
        {'1', '1', '1', '1', '1'},
        {'1', '0', '0', '1', '0'}
    };
    int maxSquareArea = maximalSquare(matrix);
    cout << "Area of the largest square containing only 1's: " << maxSquareArea << endl;

    // LONGEST INCREASING SUBSEQUENCE
    vector<int> lisArr = {10, 9, 2, 5, 3, 7, 101, 18};
    int lisLength = lengthOfLIS(lisArr);
    cout << "Length of longest increasing subsequence: " << lisLength << endl;

    // WORD BREAK
    string wordBreakStr = "leetcode";
    vector<string> wordDict = {"leet", "code"};
    bool canBreak = wordBreak(wordBreakStr, wordDict);
    cout << "Can the string \"" << wordBreakStr << "\" be segmented into words from the dictionary? " << (canBreak ? "Yes" : "No") << endl;

    // MAXIMUM PROFIT IN JOB SCHEDULING
    vector<int> startTime = {1, 2, 3, 3};
    vector<int> endTime = {3, 4, 5, 6};
    vector<int> profit = {50, 10, 40, 70};
    int maxProfit = jobScheduling(startTime, endTime, profit);
    cout << "Maximum profit from job scheduling: " << maxProfit << endl;

    // PAINT HOUSE
    vector<vector<int>> paintCosts = {
        {17, 2, 17},
        {16, 16, 5},
        {14, 3, 19}
    };
    int minPaintCost = paintHouse(paintCosts);
    cout << "Minimum cost to paint all houses: " << minPaintCost << endl;
}
