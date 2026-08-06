#include <iostream>
#include <vector>
#include <unordered_map>
#include <set>
#include <algorithm>
#include <unordered_set>
#include <string>
#include <climits>
using namespace std;

// TWO SUM
vector<int> twoSum(vector<int>& arr, int target) {
    unordered_map<int, int> numMap;

    for (int i = 0; i < arr.size(); i++) {
        int complement = target - arr[i];

        if (numMap.find(complement) != numMap.end()) {
            return {numMap[complement], i};
        }

        numMap[arr[i]] = i;
    }
    return {-1, -1};
}

// CONTAINS DUPLICATE (brute force) --> O(n^2) time and O(1) space
bool containsDuplicate0(vector<int>& arr) {
    int n = arr.size();

    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (arr[i] == arr[j]) {
                return true;
            }
        }
    }
    return false;
}

// CONTAINS DUPLICATE (optimal) --> O(n) time and O(n) space
bool containsDuplicate1(vector<int>& arr) {
    set<int> seen;
    for (int num : arr) {
        if (seen.find(num) != seen.end()) {
            return true;
        }
        seen.insert(num);
    }
    return false;
}

// CONTAINS DUPLICATE (more optimal) --> O(n) time and O(1) space
bool containsDuplicate(vector<int>& arr) {
    sort(arr.begin(), arr.end());

    for (int i = 0; i < arr.size() - 1; i++) {
        if (arr[i] == arr[i + 1]) {
            return true;
        }
    }
    return false;
}

// VALID ANAGRAM (optimal) --> O(n)
bool isAnagram(string s, string t) {
    if (s.length() != t.length()) return false;

    vector<int> freq(26);

    for (int i = 0; i < s.length(); i++) {
        freq[s[i] - 'a']++;
        freq[t[i] - 'a']--;
    }

    for (int count : freq) {
        if (count != 0) {
            return false;
        }
    }
    return true;
}

// GROUP ANAGRAMS (brute force) --> O(n.k log k) time and O(n.k) space
vector<vector<string>> groupAnagrams0(vector<string>& arr) {
    unordered_map<string, vector<string>> map;
    
    for (string s : arr) {
        string key = s;
        sort(key.begin(), key.end());
        map[key].push_back(s);
    }

    vector<vector<string>> result;
    for (auto& pair : map) {
        result.push_back(pair.second);
    }

    return result;
}

// GROUP ANAGRAMS (optimal) --> O(n.k) time and O(n.k) space
vector<vector<string>> groupAnagrams(vector<string>& arr) {
    unordered_map<string, vector<string>> map;

    for (const string& s : arr) {
        string key(26, 0);

        for (char c : s) {
            key[c - 'a']++;
        }

        map[key].push_back(s);
    }

    vector<vector<string>> result;
    for (auto& pair : map) {
        result.push_back(pair.second);
    }

    return result;
}

// TOP K FREQUENCY (brute force) --> O(n log n) time and O(n) space
vector<int> topKFrequency0(vector<int>& arr, int k) {
    unordered_map<int, int> count;
    for (int num : arr) {
        count[num]++;
    }

    vector<pair<int, int>> freqArr(count.begin(), count.end());

    sort(freqArr.begin(), freqArr.end(), [](pair<int, int>& a, pair<int, int>& b) {
        return a.second > b.second;
    });

    vector<int> result;
    for (int i = 0; i < k; i++) {
        result.push_back(freqArr[i].first);
    }
    return result;
}

// TOP K FREQUENCY (optimal) --> O(n) time and O(n) space
vector<int> topKFrequency(vector<int>& arr, int k) {
    unordered_map<int, int> count;
    for (int num : arr) {
        count[num]++;
    }

    vector<vector<int>> buckets(arr.size() + 1);
    for (const auto& pair : count) {
        buckets[pair.second].push_back(pair.first);
    }

    vector<int> result;
    for (int i = buckets.size() - 1; i >= 0 && result.size() < k; i--) {
        for (int num : buckets[i]) {
            result.push_back(num);
            if (result.size() == k) {
                return result;
            }
        }
    }

    return result;
}

// PRODUCT OF ARRAY EXCEPT SELF (brute force) --> O(n^2) time and O(1) space
vector<int> productExceptSelf0(vector<int>& arr) {
    int n = arr.size();
    vector<int> ans(n, 1);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i != j) {
                ans[i] *= arr[j];
            }
        }
    }

    return ans;
}

// PRODUCT OF ARRAY EXCEPT SELF (optimal) --> O(n) time and O(1) space
vector<int> productExceptSelf(vector<int>& arr) {
    int n = arr.size();
    vector<int> ans(n, 1);

    int prefix = 1;
    for (int i = 0; i < n; i++) {
        ans[i] = prefix;
        prefix *= arr[i];
    }

    int suffix = 1;
    for (int i = n - 1; i >= 0; i--) {
        ans[i] *= suffix;
        suffix *= arr[i];
    }

    return ans;
}

// LONGEST CONSECUTIVE SEQUENCE (brute force) --> O(n log n) time and O(n) space
int longestConsecutive0(vector<int>& arr) {
    int n = arr.size();
    sort(arr.begin(), arr.end());

    int streak = 1;
    int best = 1;

    for (int i = 1; i < n; i++) {
        if (arr[i] == arr[i - 1] + 1) {
            streak++;
        } else {
            streak = 1;
        }
        best = max(streak, best);
    }

    return best;
}

// LONGEST CONSECUTIVE SEQUENCE (optimal) --> O(n) time and O(n) space
int longestConsecutive(vector<int>& arr) {
    unordered_set<int> numSet(arr.begin(), arr.end());
    int best = 0;

    for (int n : numSet) {
        if (numSet.find(n - 1) == numSet.end()) {
            int length = 1;

            while (numSet.find(n + length) != numSet.end()) {
                length++;
            }
            
            best = max(length, best);
        }
    }

    return best;
}

// ENCODE AND DECODE STRINGS (optimal) --> O(n) time and O(1) space
string encode(vector<string>& strs) {
    string endcodedString = "";
    for (const string& w : strs) {
        endcodedString += to_string(w.length()) + "#" + w;
    }
    return endcodedString;
}

vector<string> decode(string s) {
    vector<string> result;
    int ptr = 0;

    while (ptr < s.length()) {
        int j = s.find("#", ptr);
        int length = stoi(s.substr(ptr, j - ptr));
        string word = s.substr(j + 1, length);
        result.push_back(word);
        ptr = j + 1 + length;
    }

    return result;
}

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

int main() {
    // TWO SUM
    vector<int> twoSumArr = {8, 4, 2, 6, 5, 1};
    int target = 8;
    vector<int> twoSumArrIndex = twoSum(twoSumArr, target);
    for (int i = 0; i < twoSumArrIndex.size(); i++) {
        cout << twoSumArrIndex[i] << " ";
    }
    cout << endl;

    // CONTAINS DUPLICATE
    vector<int> findDuplicate = {1, 4, 4, 2, 5};
    bool duplicate = containsDuplicate(findDuplicate);
    cout << duplicate << endl;

    // VALID ANAGRAM
    string s = "anagram";
    string t = "nagaram";
    bool isAnagramValid = isAnagram(s, t);
    cout << isAnagramValid << endl;

    // GROUP ANAGRAMS
    vector<string> groupAnagramsArr = {"eat", "tea", "tan", "ate", "nat", "bat"};
    vector<vector<string>> groupedAnagrams = groupAnagrams(groupAnagramsArr);
    for (const auto& group : groupedAnagrams) {
        for (const string& str : group) {
            cout << str << " ";
        }
        cout << endl;
    }

    // TOP K FREQUENCY
    vector<int> frequencies = {1, 1, 1, 2, 2, 3};
    int k = 2;
    vector<int> topFrequencies = topKFrequency(frequencies, k);
    for (int i = 0; i < topFrequencies.size(); i++) {
        cout << topFrequencies[i] << " ";
    }
    cout << endl;

    // PRODUCT OF ARRAY EXCEPT SELF
    vector<int> numsArr = {1, 2, 3, 4};
    vector<int> productArr = productExceptSelf(numsArr);
    for (int i = 0; i < productArr.size(); i++) {
        cout << productArr[i] << " ";
    }
    cout << endl;

    // LONGEST CONSECUTIVE SEQUENCE
    vector<int> seqArr = {100, 4, 200, 1, 2, 3};
    int longestSeq = longestConsecutive(seqArr);
    cout << longestSeq << endl;

    // ENCODE AND DECODE STRINGS
    vector<string> encodeDecodeArr = {"Hello", "World", "This", "Is", "A", "Test"};
    string encodedString = encode(encodeDecodeArr);
    cout << "Encoded String: " << encodedString << endl;
    vector<string> decodedStrings = decode(encodedString);
    cout << "Decoded Strings: ";
    for (const string& str : decodedStrings) {
        cout << str << " ";
    }
    cout << endl;

    // MAXIMUM AVERAGE SUBARRAY I
    vector<int> arrRange = {1, 12, -5, -6, 50, 3};
    int k = 4;
    double maxAvg = findMaxAverage(arrRange, k);
    cout << maxAvg << endl;
}
