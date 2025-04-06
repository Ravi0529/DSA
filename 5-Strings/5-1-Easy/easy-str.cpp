#include <iostream>
#include <vector>
#include <string>
using namespace std;

// 1 ---> Remove Outer Parentheses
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

int main() {
    // 1
    string s = "(()())(())";
    cout << removeOuterParentheses(s) << endl; // ()()()

    // 2
    string num = "52";
    cout << largestOddNumber(num) << endl; // 5

    return 0;
}
