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

// reverse a string (344) ["h", "i"] --> ["i", "h"]
void revStr(vector<char>& s) {
    int n = s.size();

    for(int i = 0; i < n; i++) {
        swap(s[i], s[n - i - 1]);
    }
}
