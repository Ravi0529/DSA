#include <iostream>
#include <vector>
#include <unordered_map>
#include <set>
#include <algorithm>
#include <unordered_set>
#include <string>
#include <climits>
using namespace std;

// MAXIMUM AVERAGE SUBARRAY I (brute force) --> O(n.k) time and O(1) space
double findMaxAverage0(vector<int>& arr, int k) {
    double maxAvg = INT_MIN;
    int n = arr.size();

    for (int i = 0; i <= n - k; i++) {
        double sum = 0;
        for (int j = i; j < i + k; j++) {
            sum += arr[j];
        }
        double currAvg = sum / k;
        maxAvg = max(currAvg, maxAvg);
    }

    return maxAvg;
}

// MAXIMUM AVERAGE SUBARRAY I (optimal) --> O(n) time and O(1) space
double findMaxAverage(vector<int>& arr, int k) {
    double currentSum = 0;

    for (int i = 0; i < k; i++) {
        currentSum += arr[i];
    }

    double maxSum = currentSum;

    for (int i = k; i < arr.size(); i++) {
        currentSum += arr[i] - arr[i - k];
        maxSum = max(currentSum, maxSum);
    }

    return maxSum / k;
}

// MAXIMUM SUM OF DISTINCT SUBARRAYS WITH LENGTH K (brute force) --> O(n.k) time and O(k) space
long long maximumSubarraySum0(vector<int>& arr, int k) {
    long long maxSum = 0;
    int n = arr.size();

    for (int i = 0; i <= n - k; i++) {
        unordered_set<int> window;
        long long currSum = 0;
        bool isValid = true;

        for (int j = i; j < i + k; j++) {
            if (window.count(arr[j])) {
                isValid = false;
                break;
            }
            window.insert(arr[j]);
            currSum += arr[j];
        }

        if (isValid) {
            maxSum = max(currSum, maxSum);
        }
    }

    return maxSum;
}
// MAXIMUM SUM OF DISTINCT SUBARRAYS WITH LENGTH K (optimal) --> O(n) time and O(k) space
long long maximumSubarraySum(vector<int>& arr, int k) {
    long long maxSum = 0;
    long long currSum = 0;
    unordered_set<int> window;
    int left = 0;

    for (int right = 0; right < arr.size(); right++) {
        while (window.count(arr[right]) || (right - left + 1) > k) {
            currSum -= arr[left];
            window.erase(arr[left]);
            left++;
        }

        currSum += arr[right];
        window.insert(arr[right]);

        if (right - left + 1 == k) {
            maxSum = max(currSum, maxSum);
        }
    }

    return maxSum;
}

// MAXIMUM POINTS YOU CAN OBTAIN FROM CARDS (optimal) --> O(n) time and O(1) space
int maxScore(vector<int>& arr, int k) {
    int leftSum = 0;
    int rightSum = 0;
    int maxSum = 0;

    for (int i = 0; i < k; i++) {
        leftSum += arr[i];
    }

    maxSum = leftSum;
    int rightIndex = arr.size() - 1;

    for (int i = k - 1; i >= 0; i--) {
        leftSum -= arr[i];
        rightSum += arr[rightIndex];
        rightIndex--;

        maxSum = max(maxSum, leftSum + rightSum);
    }

    return maxSum;
}

// LONGEST SUBSTRING WITHOUT REPEATING CHARACTERS (brute force (using set)) --> O(n) time and O(min(n, m)) space
int lengthOfLongestSubstring0(string s) {
    int maxLen = 0;

    for (int i = 0; i < s.length(); i++) {
        unordered_set<char> seen;

        for (int j = i; j < s.length(); j++) {
            if (seen.count(s[j])) {
                break;
            }
            seen.insert(s[j]);
            maxLen = max(maxLen, j - i + 1);
        }
    }

    return maxLen;
}

// LONGEST SUBSTRING WITHOUT REPEATING CHARACTERS (better) --> O(n) time and O(min(n, m)) space
int lengthOfLongestSubstring1(string s) {
    unordered_set<char> window;
    int maxLen = 0;
    int left = 0;

    for (int right = 0; right < s.length(); right++) {
        while (window.count(s[right])) {
            window.erase(s[left]);
            left++;
        }

        window.insert(s[right]);
        maxLen = max(maxLen, right - left + 1);
    }

    return maxLen;
}

// LONGEST SUBSTRING WITHOUT REPEATING CHARACTERS (optimal) --> O(n) time and O(charset) space
int lengthOfLongestSubstring(string s) {
    vector<int> last(256, -1);
    int maxLen = 0;
    int l = 0;

    for (int r = 0; r < s.length(); r++) {
        if (last[s[r]] >= l) {
            l = last[s[r]] + 1;
        }

        last[s[r]] = r;
        maxLen = max(maxLen, r - l + 1);
    }

    return maxLen;
}

// LONGEST REPEATING CHARACTER REPLACEMENT (brute force) --> O(n^2) time and O(26) space
int characterReplacement0(string s, int k) {
    int n = s.size();
    int ans = 0;

    for (int i = 0; i < n; i++) {
        vector<int> freq(26, 0);
        int maxFreq = 0;

        for (int j = i; j < n; j++) {
            freq[s[j] - 'A']++;
            maxFreq = max(maxFreq, freq[s[j] - 'A']);

            int window = j - i + 1;

            if (window - maxFreq <= k) {
                ans = max(ans, window);
            }
        }
    }

    return ans;
}

// LONGEST REPEATING CHARACTER REPLACEMENT (optimal) --> O(n) time and O(26) space
int characterReplacement(string s, int k) {
    vector<int> freq(26, 0);

    int left = 0;
    int maxFreq = 0;
    int ans = 0;

    for (int right = 0; right < s.size(); right++) {
        freq[s[right] - 'A']++;

        maxFreq = max(maxFreq, freq[s[right] - 'A']);

        while ((right - left + 1) - maxFreq > k) {
            freq[s[left] - 'A']--;
            left++;
        }

        ans = max(ans, right - left + 1);
    }

    return ans;
}

// MINIMUM WINDOW SUBSTRING (optimal) --> O(|s| + |t|) time and O(|t|) space
string minimumWindowSubstring(string s, string t) {
    if (s.empty() || t.empty()) return "";

    vector<int> need(128, 0);
    int required = 0;

    for (char c : t) {
        if (need[c] == 0) {
            required++;
        }
        need[c]++;
    }

    vector<int> window(128, 0);
    int have = 0;
    int left = 0;

    int minLen = INT_MAX;
    int minStart = 0;

    for (int right = 0; right < s.length(); right++) {
        char c = s[right];
        window[c]++;

        if (need[c] > 0 && window[c] == need[c]) {
            have++;
        }

        while (have == required) {
            if (right - left + 1 < minLen) {
                minLen = right - left + 1;
                minStart = left;
            }

            char leftChar = s[left];
            window[leftChar]--;

            if (need[leftChar] > 0 && window[leftChar] < need[leftChar]) {
                have--;
            }

            left++;
        }
    }

    return minLen == INT_MAX ? "" : s.substr(minStart, minLen);
}

int main() {
    // MAXIMUM AVERAGE SUBARRAY I
    vector<int> arrRange = {1, 12, -5, -6, 50, 3};
    int k1 = 4;
    double maxAvg = findMaxAverage(arrRange, k1);
    cout << maxAvg << endl;

    // MAXIMUM SUM OF DISTINCT SUBARRAYS WITH LENGTH K
    vector<int> arr1 = {1, 5, 4, 2, 9, 9, 9};
    int k2 = 3;
    long long maxSubArr = maximumSubarraySum(arr1, k2);
    cout << maxSubArr << endl;

    // MAXIMUM POINTS YOU CAN OBTAIN FROM CARDS
    vector<int> cardPoints = {1, 2, 3, 4, 5, 6, 1};
    int k3 = 3;
    int finalScore = maxScore(cardPoints, k3);
    cout << finalScore << endl;

    // LONGEST SUBSTRING WITHOUT REPEATING CHARACTERS
    string alphabets = "abcabcbb";
    int longestSubStr = lengthOfLongestSubstring(alphabets);
    cout << longestSubStr << endl;

    // LONGEST REPEATING CHARACTER REPLACEMENT
    string chars = "ABAABABBA";
    int charReplacement = characterReplacement(chars, 1);
    cout << charReplacement << endl;

    // MINIMUM WINDOW SUBSTRING
    string s = "BANCABYUHNFRDCAB";
    string t = "ABC";
    string minWindow = minimumWindowSubstring(s, t);
    cout << minWindow << endl;
}
