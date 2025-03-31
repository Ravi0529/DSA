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

// 2 ---> Find nth root of m (n root m)
// Time complexity: O(logm * logn)
// Space complexity: O(1)
int checkPower(int mid, int n, int m) {
    long long ans = 1;
    for (int i = 1; i <= n; i++) {
        ans *= mid;
        if (ans > m) return 2;
    }
    if (ans == m) return 1;
    return 0;
}
  
int nthRoot(int n, int m) {
    int low = 1, high = m;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        int midM = checkPower(mid, n, m);
        if (midM == 1) return mid;
        else if (midM == 0) low = mid + 1;
        else high = mid - 1;
    }
    return -1;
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

    // 2
    int m;
    cout << "Enter m: ";
    cin >> m;
    cout << "Enter n: ";
    cin >> n;
    ans = nthRoot(n, m);
    if (ans == -1) cout << "No such root exists" << endl;
    else cout << n << "th root of " << m << " is: " << ans << endl;

    return 0;
}