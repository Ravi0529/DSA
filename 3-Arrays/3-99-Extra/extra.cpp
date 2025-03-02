#include <iostream>
#include <vector>
using namespace std;

// Plus One ---> Example: [1,2,3] ---> [1,2,4]
// Brute force acc to me
// error coming up in it: Line 8: Char 23: runtime error: signed integer overflow: 7285091295366732843 * 10 cannot be represented in type 'long long' (solution.cpp)
// SUMMARY: UndefinedBehaviorSanitizer: undefined-behavior prog_joined.cpp:17:23
// Time complexity: O(n)
// Space complexity: O(n)
vector<int> plusOne(vector<int>& arr) {
    int n = arr.size();
    long long num = 0, num1;
    vector<int> ans;
    for (int i = 0; i < n; i++) {
        num = num * 10 + arr[i];
    }
    num += 1;
    while (num > 0) {
        num1 = num % 10;
        ans.insert(ans.begin(), num1);
        num /= 10;
    }
    return ans;
}

int main() {
    vector<int> arr = {9,9,9};
    vector<int> ans = plusOne(arr);
    for (auto iter: ans) {
        cout << iter << " ";
    }
    return 0;
}
