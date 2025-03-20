#include <iostream>
#include <vector>
using namespace std;

// PROBLEM NUMBER - 441 - Arranging Coins
// Brute force approach
// Time complexity: O(sqrt(n))
// Space complexity: O(1)
int arrangeCoins(int n) {
    int row = 0;
    while (n >= row + 1) {
        row++;
        n -= row;
    }
    return row;
}

// Optimal approach
// Time complexity: O(logn)
// Space complexity: O(1)
int arrangeCoins(int n) {
    int low = 0, high = n;
    while (low <= high) {
        long long mid = low + (high - low) / 2;
        long long sum = mid * (mid + 1) / 2;
        if (sum == n) return mid;
        else if (sum < n) low = mid + 1;
        else high = mid - 1;
    }
    return high;
}

int main() {
    int n = 5;
    cout << arrangeCoins(n) << endl;
    return 0;
}
