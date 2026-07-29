#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

// TWO SUM 1 (Array is not sorted) (brute force) --> O(n^2) (#1)
vector<int> twoSum1(vector<int>& arr, int target) {
    int n = arr.size();
    for (int i = 0; i <= n - 2; i++) {
        for (int j = i + 1; j <= n - 1; j++) {
            if (arr[i] + arr[j] == target) {
                return {i, j};
            }
        }
    }
    return {-1, -1};
}

// TWO SUM 1 (Array is not sorted) (optimal) --> O(n) (#1)
vector<int> twoSum1Optimal(vector<int>& arr, int target) {
    unordered_map<int, int> numMap;

    for (int i = 0; i < arr.size(); i++) {
        int complement = target - arr[i];

        if (numMap.find(complement) != numMap.end()) {
            return {numMap[complement], i};
        }

        numMap[arr[i]] = i;
    }

    return {-1, -1};
}

// TWO SUM 2 (Array is sorted) (brute force) --> O(n^2)
vector<int> twoSum2(vector<int>& arr, int target) {
    int n = arr.size();
    for (int i = 0; i <= n - 2; i++) {
        for (int j = i + 1; j <= n - 1; j++) {
            if (arr[i] + arr[j] == target) {
                return {i + 1, j + 1};
            }
        }
    }
    return {-1, -1};
}

// TWO SUM 2 (Array is sorted) (optimal) --> O(n)
vector<int> twoSum2Optimal(vector<int>& arr, int target) {
    int low = 0;
    int high = arr.size() - 1;
    while (low < high) {
        if (arr[low] + arr[high] == target) {
            return {low + 1, high + 1};
        } else if (arr[low] + arr[high] < target) {
            low++;
        } else {
            high--;
        }
    }
    return {-1, -1};
}

// VALID PALINDROME (string - removing all non-alphanumeric chars)
// BRUTE FORCE APPROACH? --> remove all non-alphanumeric chars, rev the string and check both the strings are identical or not --> O(n) both time and "SPACE"
// OPTIMAL APPROACH? --> Two pointers --> O(n) time and O(1) "SPACE"

// using 2 pointers --> still O(n) space
bool isValidPalindrome0(string str) {
    string newS;

    for (char c : str) {
        if (isalpha(c)) {
            newS += tolower(c);
        } else if (isdigit(c)) {
            newS += c;
        }
    }

    int left = 0;
    int right = newS.size() - 1;
    while (left < right) {
        if (newS[left] != newS[right]) {
            return false;
        }
        left++;
        right--;
    }

    return true;
}

// using 2 pointers --> O(1) space
bool isValidPalindrome(string str) {
    int left = 0;
    int right = str.size() - 1;

    while (left < right) {
        while (left < right && !isalnum(str[left])) {
            left++;
        }

        while (left < right && !isalnum(str[right])) {
            right--;
        }

        if (tolower(str[left]) != tolower(str[right])) {
            return false;
        }

        left++;
        right--;
    }
    return true;
}

int main() {
    // TWO SUM 1 (Array is not sorted)
    vector<int> twoSum1arr = {3, 2, 8, 1, 6};
    int target1 = 3;
    vector<int> twoSum1Index = twoSum1Optimal(twoSum1arr, target1);
    for (int i = 0; i < twoSum1Index.size(); i++) {
        cout << twoSum1Index[i] << " ";
    }
    cout << endl;

    // TWO SUM 2 (Array is sorted)
    vector<int> twoSum2arr = {1, 2, 4, 6, 8};
    int target2 = 10;
    vector<int> twoSum2Index = twoSum2Optimal(twoSum2arr, target2);
    for (int i = 0; i < twoSum2arr.size(); i++) {
        cout << twoSum2arr[i] << " ";
    }
    cout << endl;

    // VALID PALINDROME
    string palindromeStr = "My name is Ravi, my roll no. is 5";
    bool palindromeResult = isValidPalindrome(palindromeStr);
    cout << palindromeResult << endl;
}
