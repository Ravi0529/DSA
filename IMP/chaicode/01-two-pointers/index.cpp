#include <iostream>
#include <vector>
#include <unordered_map>
#include <set>
#include <algorithm>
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

// 3SUM (brute force) --> O(n^3) time and O(n) space
vector<vector<int>> threeSum0(vector<int>& arr) {
    set<vector<int>> uniqueTriplets;
    int n = arr.size();
    
    for (int i = 0; i < n - 2; i++) {
        for (int j = i + 1; j < n - 1; j++) {
            for (int k = j + 1; k < n; k++) {
                if (arr[i] + arr[j] + arr[k] == 0) {
                    vector<int> triplet = {arr[i], arr[j], arr[k]};
                    sort(triplet.begin(), triplet.end());

                    uniqueTriplets.insert(triplet);
                }
            }
        }
        return vector<vector<int>>(uniqueTriplets.begin(), uniqueTriplets.end());
    }
}

// 3SUM (optimal) --> O(n^2) time and O(1) space
vector<vector<int>> threeSum(vector<int> arr) {
    sort(arr.begin(), arr.end());
    vector<vector<int>> result = {};
    int n = arr.size();

    for (int i = 0; i < n - 2; i++) {
        if (i > 0 && arr[i] == arr[i - 1]) {
            continue;
        }
        int left = i + 1;
        int right = n - 1;

        while (left < right) {
            int total = arr[i] + arr[left] + arr[right];

            if (total == 0) {
                result.push_back({arr[i], arr[left], arr[right]});
                left++;
                right--;

                while (left < right && arr[left] == arr[left - 1]){
                    left++;
                }
                while (left < right && arr[right] == arr[right + 1]) {
                    right--;
                }
            } else if (total < 0) {
                left++;
            } else {
                right--;
            }
        }
    }

    return result;
}

// CONTAINER WITH MOST WATER (brute force) --> O(n^2)
int maxArea0(vector<int>& arr) {
    int max = 0;
    int n = arr.size();

    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            int area = (j - i) * min(arr[i], arr[j]);

            if (area > max) {
                max = area;
            }
        }
    }
    return max;
}

// CONTAINER WITH MOST WATER (optimal) --> O(n)
int maxArea(vector<int>& arr) {
    int maxNo = 0;
    int left = 0;
    int right = arr.size() - 1;

    while (left < right) {
        int area = (right - left) * min(arr[left], arr[right]);
        maxNo = max(maxNo, area);

        if (arr[left] <= arr[right]) {
            left++;
        } else {
            right--;
        }
    }
    return maxNo;
}

// VALID TRIANGLE NUMBER (brute force) --> O(n^3)
int triangleNumber(vector<int>& arr) {
    int count = 0;
    int n = arr.size();

    for (int i = 0; i < n - 2; i++) {
        for (int j = i + 1; j < n - 1; j++) {
            for (int k = j + 1; k < n; k++) {
                if (arr[i] + arr[j] > arr[k]) {
                    count++;
                }
            }
        }
    }

    return count;
}

// VALID TRIANGLE NUMBER (optimal) --> O(n^2)
int triangleNumber(vector<int>& arr) {
    sort(arr.begin(), arr.end());
    int count = 0;

    for (int k = arr.size() - 1; k > 1; k--) {
        int left = 0;
        int right = k - 1;

        while (left < right) {
            if (arr[left] + arr[right] > arr[k]) {
                count += right - left;
                right--;
            } else {
                left++;
            }
        }
    }

    return count;
}

// MOVE ZEROES (brute force) --> O(n) time and O(n) space
void moveZeroes0(vector<int>& arr) {
    int n = arr.size();
    vector<int> aux(n, 0);
    int write = 0;

    for (int i = 0; i < n; i++) {
        if (arr[i] != 0) {
            aux[write++] = arr[i];
        }
    }
    arr = aux;
}

// MOVE ZEROES (optimal) --> O(n) time and O(1) space
void moveZeroes(vector<int>& arr) {
    int slow = 0;

    for (int fast = 0; fast < arr.size(); fast++) {
        if (arr[fast] != 0) {
            swap(arr[slow], arr[fast]);
            slow++;
        }
    }
}

// SORT COLORS (brute force) --> O(n) time and O(1) space
// counting sort - here we use to count the number of 0's, 1's and 2's and then in second loop just add(update) the number of 0's, 1's and 2's on their right position in the array

// SORT COLORS (better) --> O(n) time and O(1) space
// two pass swap - here firstly count the number of 0's in the array(store then in a variable let say "write") and swap then all zeroes in the starting so 0's are sorted. Then start another loop from "write" to the end and check if the number is 2 then swap it with the end pointer so now all the 2's are sorted. (Hence, the array is sorted)

// SORT COLORS (optimal) --> O(n) time and O(1) space --> DUTCH FLAG METHOD
void sortColors(vector<int>& arr) {
    int n = arr.size();
    int low = 0;
    int mid = 0;
    int high = n - 1;

    while (mid <= high) {
        if (arr[mid] == 0) {
            swap(arr[low], arr[mid]);
            low++;
            mid++;
        } else if (arr[mid] == 1) {
            mid++;
        } else {
            swap(arr[mid], arr[high]);
            high--;
        }
    }
}

// TRAPPING RAIN WATER (optimal) --> O(n)
int trap(vector<int>& arr) {
    int left = 0;
    int right = arr.size() - 1;
    int maxL = 0;
    int maxR = 0;
    int total = 0;

    while (left < right) {
        if (arr[left] < arr[right]) {
            if (arr[left] >= maxL) {
                maxL = arr[left];
            } else {
                total += maxL - arr[left];
            }
            left++;
        } else {
            if (arr[right] >= maxR) {
                maxR = arr[right];
            } else {
                total += maxR - arr[right];
            }
            right--;
        }
    }

    return total;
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

    // 3SUM
    vector<int> threeSumArr = {-1, 0, 1, 2, -1, -4};
    vector<vector<int>> threeSumResult = threeSum(threeSumArr);
    cout << "3Sum Triplets:" << endl;
    for (const auto& triplet : threeSumResult) {
        cout << "[ ";
        for (int num : triplet) {
            cout << num << " ";
        }
        cout << "]" << endl;
    }

    // CONTAINER WITH MOST WATER
    vector<int> height = {1, 8, 6, 2, 5, 4, 8, 3, 7};
    int maxAreaResult = maxArea(height);
    cout << maxAreaResult << endl;

    // VALID TRIANGLE NUMBER
    vector<int> triangle = {2, 2, 3, 4};
    int validTriangles = triangleNumber(triangle);
    cout << validTriangles << endl;

    // MOVE ZEROES
    vector<int> nonZeroArr = {0, 1, 0, 3, 12};
    moveZeroes(nonZeroArr);
    for (int i = 0; i < nonZeroArr.size(); i++) {
        cout << nonZeroArr[i] << endl;
    }

    // SORT COLORS
    vector<int> colors = {2, 0, 2, 1, 1, 0};
    sortColors(colors);
    for (int i = 0; i < colors.size(); i++) {
        cout << colors[i] << endl;
    }

    // TRAPPING RAIN WATER
    vector<int> rainWater = {0, 1, 0, 2, 1, 0, 1, 3, 2, 1, 2, 1};
    int trapResult = trap(rainWater);
    cout << trapResult << endl;
}
