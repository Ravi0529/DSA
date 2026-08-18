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
using namespace std;

// VALID PARENTHESE (brute force) --> O(n^2) time and O(n) space
bool isValid0(string s) {
    int length = -1;

    while (s.length() != length) {
        length = s.length();

        size_t pos = s.find("()");
        if (pos != string::npos) s.erase(pos, 2);

        pos = s.find("[]");
        if (pos != string::npos) s.erase(pos, 2);

        pos = s.find("{}");
        if (pos != string::npos) s.erase(pos, 2);
    }

    return s.empty();
}

// VALID PARENTHESE (optimal) --> O(n) time and O(n) space
bool isValid(string s) {
    stack<char> st;

    for (char c : s) {
        if (c == '(' || c == '{' || c == '[') {
            st.push(c);
        } else {
            if (st.empty()) return false;

            char top = st.top();
            if ((c == ')' && top == '(') || 
                (c == '}' && top == '{') || 
                (c == ']' && top == '[')) {
                st.pop();
            } else {
                return false;
            }
        }
    }

    return st.empty();
}

// DECODED STRING (optimal) --> O(output) time and O(output) or O(n) space
string decodeString(string s) {
    stack<int> counts;
    stack<string> strings;
    string currentString = "";
    int k = 0;

    for (char ch : s) {
        if (isdigit(ch)) {
            k = k * 10 + (ch - '0');
        } else if (ch == '[') {
            counts.push(k);
            strings.push(currentString);
            k = 0;
            currentString = "";
        } else if (ch == ']') {
            string decodedString = strings.top();
            strings.pop();

            int count = counts.top();
            counts.pop();

            for (int i = 0; i < count; i++) {
                decodedString += currentString;
            }
            currentString = decodedString;
        } else {
            currentString += ch;
        }
    }

    return currentString;
}

// LONGEST VALID PARENTHESES (optimal) --> O(n) time and space
int longestValidParentheses(string s) {
    stack<int> st;
    st.push(-1);
    int best = 0;

    for (int i = 0; i < s.length(); i++) {
        if (s[i] == '(') {
            st.push(i);
        } else {
            st.pop();

            if (st.empty()) {
                st.push(i);
            } else {
                best = max(best, i - st.top());
            }
        }
    }

    return best;
}

// DAILY TEMPERATURES (optimal) --> O(n) time and space
vector<int> dailyTemperatures(vector<int>& temp) {
    int n = temp.size();

    vector<int> ans(n, 0);
    stack<int> st;

    for (int i = 0; i < n; i++) {
        while (!st.empty() && temp[st.top()] < temp[i]) {
            int j = st.top();
            st.pop();
            ans[j] = i - j;
        }
        st.push(i);
    }

    return ans;
}

// LARGEST RECTANGLE IN HISTOGRAM (optimal) --> O(n) time and space
int largestRectangleArea(vector<int>& arr) {
    stack<int> st;
    int maxArea = 0;
    int n = arr.size();

    for (int i = 0; i <= n; i++) {
        int currHeight = (i == n) ? 0 : arr[i];

        while (!st.empty() && currHeight < arr[st.top()]) {
            int h = arr[st.top()];
            st.pop();

            int w = st.empty() ? i : i - st.top() - 1;
            maxArea = max(maxArea, h * w);
        }
        st.push(i);
    }

    return maxArea;
}

int main() {
     // VALID PARENTHESE
     string parentheses = "{[()]}";
     bool isValidStr = isValid(parentheses);
     cout << isValidStr << endl;

     // DECODE STRING
     string str1 = "3[a2[c]]";
     string decodedStr = decodeString(str1);
     for (char c : decodedStr) {
        cout << c;
     }
     cout << endl;

     // LONGEST VALID PARENTHESES
     string str2 = ")()())";
     int longestParentheses = longestValidParentheses(str2);
     cout << longestParentheses << endl;

     // DAILY TEMPERATURES
     vector<int> temp = {73, 74, 75, 71, 69, 72, 76, 73};
     vector<int> tempResult = dailyTemperatures(temp);
     for (int s : tempResult) {
        cout << s;
     }
     cout << endl;

     // LARGEST RECTANGLE IN HISTOGRAM
     vector<int> hist = {2, 1, 5, 6, 2, 3};
     int largestArea = largestRectangleArea(hist);
     cout << largestArea;
}
