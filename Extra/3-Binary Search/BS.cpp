#include <iostream>
#include <vector>
using namespace std;

// PROBLEM NUMBER - 441
// Arranging Coins
// You have a total of n coins that you want to form in a staircase shape, where every k-th row must have exactly k coins.

// it basically returns the number of complete rows
// both the approaches are using k(k+1)/2 <= n
// in approach 1: k^2/2 <= n ---> k^2 <= 2n ---> k <= sqrt(2n) === sqrt(n)
// in approach 2: we are using binary search to find the value of k

// Brute force approach
// Time complexity: O(sqrt(n))
// Space complexity: O(1)
// Try dry run to understand the approach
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
    int low = 1, high = n;
    while (low <= high) {
        long long mid = low + (high - low) / 2;
        long long sum = mid * (mid + 1) / 2; // sum of first mid natural numbers ---> Eg.: n(n+1)/2 <= 8
        if (sum == n) return mid;
        else if (sum < n) low = mid + 1;
        else high = mid - 1;
    }
    return high;
}

int main() {
    int n = 8;
    cout << arrangeCoins(n) << endl;
    return 0;
}
