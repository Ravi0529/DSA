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

using namespace std;

// reverse a string (344) --> ["h", "i"] --> ["i", "h"]
void revStr(vector<char>& s) {
    int n = s.size();

    for(int i = 0; i < n; i++) {
        swap(s[i], s[n - i - 1]);
    }
}

// length of last word (58) --> s = "i am Ravi  " --> len = 4
int lenOfLastWord(string s) {
    int i = s.length() - 1;

    while(i >= 0 && s[i] == ' ') {
        i--;
    }

    int length = 0;

    while(i >= 0 && s[i] != ' ') {
        length++;
        i--;
    }

    return length;
}

// add binary (67)
string addBinary(string a, string b) {
    int i = a.size() - 1;
    int j = b.size() - 1;

    int carry = 0;
    string ans;

    while (i >= 0 || j >= 0 || carry) {
        int sum = carry;

        if (i >= 0) sum += a[i--] - '0';
        if (j >= 0) sum += b[j--] - '0';

        ans += (sum % 2) + '0';
        carry = sum / 2;
    }

    reverse(ans.begin(), ans.end());

    return ans;
}
