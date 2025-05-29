#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
using namespace std;

// 1 ---> Remove Outer Parentheses // can we optimize it more?
// Time complexity: O(n)
// Space complexity: O(n)
string removeOuterParentheses(string s) {
    int count = 0;
    string ans = "";
    for (int i = 0; i < s.length(); i++) {
        if (s[i] == ')') count--;
        if (count != 0) ans.push_back(s[i]);
        if (s[i] == '(') count++;
    }
    return ans;
}

// 2 ---> Largest Odd Number in a String
// Time complexity: O(n)
// Space complexity: O(1)
string largestOddNumber(string num) {
    for (int i = num.length(); i >= 0; i--) {
        // if ((int)num[i] % 2 != 0) return num.substr(0, i + 1); // also works
        if ((num[i] - '0') % 2 != 0) return num.substr(0, i + 1); // better way
    }
    return "";
}

// 3 ---> Reverse words in the string // can we optimize it more?
// Time complexity: O(n)
// Space complexity: O(n)
string reverseWords(string s) {
    string temp = "", ans = "";
    int left = 0, right = s.length() - 1;

    while (left <= right && s[left] == ' ') left++;
    while (right >= left && s[right] == ' ') right--;

    while (left <= right) {
        char ch = s[left];
        if (ch != ' ') {
            temp += ch;
        }
        else if (!temp.empty()) { // it will not take the extra spaces between the words
        // else if (ch != ' ') {
            if (!ans.empty()) ans = temp + " " + ans;
            // if (ans != "") ans = temp + " " + ans;
            else ans = temp;
            temp = "";
        }
        left++;
    }
    if (!temp.empty()) {
        if (!ans.empty()) ans = temp + " " + ans;
        else ans = temp;
    }
    return ans;
}

// 4 ---> Longest common prefix
// Time complexity: O(n * m) where n is the number of strings and m is the length of the shortest string
// Space complexity: O(1)
string longestCommonPrefix(vector<string>& strs) {
    if (strs.empty()) return "";

    for (int i = 0; i < strs[0].size(); i++) {
        char ch = strs[0][i];
        for (int j = 1; j < strs.size(); j++) {
            if (i >= strs[j].size() || strs[j][i] != ch) {
                return strs[0].substr(0, i);
            }
        }
    }

    return strs[0];
}

// 5 ---> Isomorphic Strings
// Time complexity: O(n)
// Space complexity: O(1)
bool isIsomorphic(string s, string t) {
    if (s.length() != t.length()) return false;

    unordered_map<char, char> m1, m2;

    for (int i = 0; i < s.length(); i++) {
        if (m1.find(s[i]) != m1.end()) {
            if (m1[s[i]] != t[i]) return false;
        }
        else if (m2.find(t[i]) != m2.end()) {
            if (m2[t[i]] != s[i]) return false;
        }
        else {
            m1[s[i]] = t[i];
            m2[t[i]] = s[i];
        }
    }
    return true;
}

// 6 ---> Rotate String
// Time complexity: O(n)
// Space complexity: O(n)
bool rotateString(string s, string goal) {
    if (s.length() != goal.length()) return false;

    string temp = s + s;
    return temp.find(goal) != string::npos;
}

// 7 ---> Valid Anagram
// Time complexity: O(n)
// Space complexity: O(1)
bool isAnagram(string s, string t) {
    if (s.length() != t.length()) return false;

    vector<int> freq(26, 0); // array of size 26 initialized to 0
    for (int i = 0; i < s.length(); i++) {
        freq[s[i] - 'a']++; // explain this again, not clear
        freq[t[i] - 'a']--;
    }

    for (int count: freq) {
        if (count != 0) return false;
    }
    return true;
}

// 8 ---> Maximum Nested Parentheses Depth
// Time complexity: O(n)
// Space complexity: O(1)
int maxDepth(string s) {
    int depth = 0;
    int maxDepth = 0;

    for (char ch: s) {
        if (ch == '(') {
            depth++;
            maxDepth = max(maxDepth, depth);
        }
        else if (ch == ')') {
            depth--;
        }
    }
    return maxDepth;
}

// 9.1 ---> Roman to Integer
// Time complexity: O(n)
// Space complexity: O(1)
// This is bit slower than the optimized version because of the unordered_map (same time complexity but slower)
int romanToInt(string s) {
    unordered_map<char, int> roman = {
        {'I', 1}, {'V', 5}, {'X', 10}, {'L', 50},
        {'C', 100}, {'D', 500}, {'M', 1000}
    };
    int total = 0;
    int prev = 0;

    for (int i = s.size() - 1; i >= 0; i++) {
        int curr = roman[s[i]];
        if (curr < prev) total -= curr;
        else total += curr;
        prev = curr;
    }
    return total;
}

// 9.2 ---> Optimized Roman to Integer
// Time complexity: O(n)
// Space complexity: O(1)
// Comparatively faster than the previous version because of the switch case
int romanCharToInt(char c) {
    switch (c) {
        case 'I': return 1;
        case 'V': return 5;
        case 'X': return 10;
        case 'L': return 50;
        case 'C': return 100;
        case 'D': return 500;
        case 'M': return 1000;
        default: return 0;
    }
}

int romanToInt(string s) {
    int total = 0;
    int prev = 0;

    for (int i = s.size() - 1; i >= 0; i--) {
        int curr = romanCharToInt(s[i]);
        if (curr < prev) total -= curr;
        else total += curr;
        prev = curr;
    }
    return total;
}

// 10 ---> String to Integer (atoi)
// Time complexity: O(n)
// Space complexity: O(1)
int myAtoi(string s) {
    int i = 0, n = s.length();

    while (i < n && s[i] == ' ') {
        i++;
    }

    int sign = 1;
    if (i < n && (s[i] == '+' || s[i] == '-')) {
        if (s[i] == '-') sign = -1;
        i++;
    }

    long result = 0;
    while (i < n && isdigit(s[i])) {
        int digit = s[i] - '0';
        result = result * 10 + digit;
        if (sign * result <= INT_MIN) return INT_MIN;
        if (sign * result >= INT_MAX) return INT_MAX;
        i++;
    }
    return static_cast<int>(sign * result); // C++ type conversion operator that safely converts one type to another at compile-time
}

int main() {
    // 1
    string s = "(()())(())";
    cout << removeOuterParentheses(s) << endl; // ()()()

    // 2
    string num = "52";
    cout << largestOddNumber(num) << endl; // 5

    // 3
    string str = "  Pizza    Love  I   ";
    cout << reverseWords(str) << endl; // "I Love Pizza"

    // 4
    vector<string> strs = {"flower", "flow", "flight"};
    cout << longestCommonPrefix(strs) << endl; // "fl"

    // 5
    string s1 = "egg", t1 = "add";
    cout << isIsomorphic(s1, t1) << endl; // true

    // 6
    string s2 = "abcde", goal = "cdeab";
    cout << rotateString(s2, goal) << endl; // true

    // 7
    string s3 = "anagram", t2 = "nagaram";
    cout << isAnagram(s3, t2) << endl; // true

    // 8
    string s4 = "(1+(2*3)+((8)/4))+1";
    cout << maxDepth(s4) << endl; // 3

    // 9.1 and 9.2
    string roman = "MCMXCIV";
    cout << romanToInt(roman) << endl; // 1994

    // 10
    string strNum = "   -42bq";
    cout << myAtoi(strNum) << endl; // -42

    return 0;
}
