#include <iostream>
#include <vector>
using namespace std;

// 1.1 ---> Find the square root of a number
// brute force soln
// Time complexity: O(n)
// Space complexity: O(1)
int squareRoot(int n) {
    int ans = -1;
    for (int i = 0; i <= n; i++) {
        if (i * i <= n) {
            ans = i;
        }
        else break;
    }
    return ans;
}

// 1.2
// Binary search soln
// Time complexity: O(logn)
// Space complexity: O(1)
int floorSqrt(int n) {
    if (n == 1) return 1;
    int ans = -1;
    int low = 0, high = n - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if ((mid * mid) <= n) {
            ans = mid;
            low = mid + 1;
        }
        else high = mid - 1;
    }
    return ans;
}

int main() {
    int n;
    cout << "Enter a number: ";
    cin >> n;
    int ans = squareRoot(n);
    // 1.1
    cout << "Square root of " << n << " is: " << ans << endl;

    // 1.2
    ans = floorSqrt(n);
    cout << "Square root of " << n << " is: " << ans << endl;

    return 0;
}