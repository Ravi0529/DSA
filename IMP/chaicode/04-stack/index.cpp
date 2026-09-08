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

// BASEBALL GAME (optimal) --> O(n) time and O(n) space
int calPoints(vector<string>& ops) {
    stack<int> st;

    for (const string& op : ops) {
        if (op == "+") {
            int top = st.top(); st.pop();
            int newTop = top + st.top();
            st.push(top);
            st.push(newTop);
        } else if (op == "D") {
            st.push(2 * st.top());
        } else if (op == "C") {
            st.pop();
        } else {
            st.push(stoi(op));
        }
    }

    int total = 0;
    while (!st.empty()) {
        total += st.top();
        st.pop();
    }

    return total;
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

// MIN STACK (optimal) --> O(1) time per operation and O(n) space
class MinStack {
private:
    stack<int> st;
    stack<int> minSt;

public:
    MinStack() {
    }

    void push(int val) {
        st.push(val);

        if (minSt.empty()) {
            minSt.push(val);
        } else {
            minSt.push(min(val, minSt.top()));
        }
    }

    void pop() {
        st.pop();
        minSt.pop();
    }

    int top() {
        return st.top();
    }

    int getMin() {
        return minSt.top();
    }
};

// EVALUATE REVERSE POLISH NOTATION (optimal) --> O(n) time and space
int evalRPN(vector<string>& tokens) {
    stack<int> st;

    for (const string& token : tokens) {
        if (token == "+" || token == "-" || token == "*" || token == "/") {
            int right = st.top(); st.pop();
            int left = st.top(); st.pop();

            if (token == "+") st.push(left + right);
            else if (token == "-") st.push(left - right);
            else if (token == "*") st.push(left * right);
            else if (token == "/") st.push(left / right);
        } else {
            st.push(stoi(token));
        }
    }

    return st.top();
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
     cout << largestArea << endl;

    // MIN STACK
    MinStack minStack;
    minStack.push(-2);
    minStack.push(0);
    minStack.push(-3);
    cout << minStack.getMin() << endl; // return -3
    minStack.pop();
    cout << minStack.top() << endl;    // return 0
    cout << minStack.getMin() << endl; // return -2
    minStack.pop();
    cout << minStack.getMin() << endl; // return -2

    // EVALUATE REVERSE POLISH NOTATION
    vector<string> tokens = {"3", "2", "+", "1", "/"};
    int finalResult = evalRPN(tokens);
    cout << finalResult << endl;

    // BASEBALL GAME
    vector<string> ops = {"5", "2", "C", "D", "+"};
    int totalPoints = calPoints(ops);
    cout << totalPoints << endl;
}
