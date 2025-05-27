#include <iostream>
#include <vector>
using namespace std;

// PROBLEM NUMBER - 66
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

// Plus One ---> Example: [1,2,3] ---> [1,2,4]
// Optimized solution
// Time complexity: O(n)
// Space complexity: O(1)
vector<int> plusOne(vector<int>& arr) {
    int n = arr.size();
    for (int i = n - 1; i >= 0; i--) {
        if (arr[i] < 9) {
            arr[i]++;
            return arr;
        }
        arr[i] = 0;
    }
    arr.insert(arr.begin(), 1);
    return arr;
}

// Problem Number - 3024
// Type of Triangle
// Time complexity: O(1)
// Space complexity: O(1)
string triangleType(vector<int>& nums) {
    int a = nums[0], b = nums[1], c = nums[2];
    if (a + b <= c || b + c <= a || a + c <= b) return "none";

    if (a == b && b == c) return "equilateral";
    if (a == b || b == c || c == a) return "isosceles";
    else return "scalene";
}

// Problem Number - 1550
// Three Consecutive Odds
// Time complexity: O(n)
// Space complexity: O(1)
bool threeConsecutiveOdds(vector<int>& arr) {
    int count = 0;
    for (int num : arr) {
        if (num % 2 != 0) {
            count++;
            if (count == 3) return true;
        } else {
            count = 0;
        }
    }
    return false;
}

int main() {
    // Plus One
    vector<int> arr = {9,9,9};
    vector<int> ans = plusOne(arr);
    for (auto iter: ans) {
        cout << iter << " ";
    }
    return 0;

    // Type of Triangle
    vector<int> nums = {3, 4, 5};
    cout << triangleType(nums) << endl; // scalene

    // Three Consecutive Odds
    vector<int> arr2 = {1, 2, 3, 4, 5};
    cout << (threeConsecutiveOdds(arr2) ? "true" : "false") << endl; // true
}
