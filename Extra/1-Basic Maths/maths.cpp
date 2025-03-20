#include <iostream>
#include <vector>
using namespace std;

// PROBLEM NUMBER - 1780
// Check if Number is a Sum of Powers of Three
// Time complexity: O(logn) with base 3
// Space complexity: O(1)
// How this works:
// Every integer can be represented uniquely in base 3.
// If n is a sum of distinct powers of three, then its base-3 representation must only contain 0s and 1s (no 2s).
// We check this by taking modulus (%) and integer division (/) by 3.
bool checkPowersOfThree(int n) {
    while (n > 0) {
        if (n % 3 == 2) return false;
        n /= 3;
    }
    return true;
}

int main() {
    int n = 21;
    cout << checkPowersOfThree(n) << endl;
    return 0;
}
