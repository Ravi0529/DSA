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
#include <array>

using namespace std;

// SINGLE NUMBER (optimal) --> O(n) time and O(1) space
int singleNumber(vector<int>& arr) {
    int n = arr.size();
    int xorr = 0;

    for (int i = 0; i < n; i++) {
        xorr = xorr ^ arr[i];
    }

    return xorr;
}

// NUMBER OF 1 BITS (optimal) --> O(n) time and O(1) space
int hammingWeight(int n) {
    int count = 0;

    while (n != 0) {
        n &= (n - 1);
        count++;
    }

    return count;
}

// MISSING NUMBER (optimal) --> O(n) time and O(1) space
// 1 approach is using xor and another one is suming up the actual arr numbers and the numbers from 1 to n and just subtract them to get the missing number
int missingNumber(vector<int>& nums) {
    int n = nums.size();
    int xor1 = 0;
    int xor2 = 0;

    for (int i = 0; i < n; i++) {
        xor1 ^= nums[i];
        xor2 ^= (i + 1);
    }

    return xor1 ^ xor2;
}

int main() {
    // SINGLE NUMBER
    vector<int> singleNumArr = {2, 2, 1};
    int singleNumResult = singleNumber(singleNumArr);
    cout << singleNumResult << endl;

    // NUMBER OF 1 BITS
    int number = 11;
    int oneBitResult = hammingWeight(number);
    cout << oneBitResult << endl;

    // MISSING NUMBER
    vector<int> missingNumArr = {3, 0, 1};
    int missingNumResult = missingNumber(missingNumArr);
    cout << missingNumResult << endl;
}
