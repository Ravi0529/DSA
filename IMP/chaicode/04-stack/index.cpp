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

int main() {
     // VALID PARENTHESE
     string parentheses = "{[()]}";
     bool isValidStr = isValid(parentheses);
     cout << isValidStr << endl;
}
