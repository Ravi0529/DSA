#include <iostream>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <algorithm>
#include <climits>

using namespace std;

// largest element
int largestEle(vector<int>& arr, int n) {
    int max = INT_MIN;

    for(int i = 0; i < n; i++) {
        if(arr[i] > max) {
            max = arr[i];
        }
    }

    return max;
}

// 2nd largest element
int secondLargestEle(vector<int>& arr, int n) {
    int l = INT_MIN;
    int sl = INT_MIN;

    if(n < 2) return -1;

    for(int i = 0; i < n; i++) {
        if(arr[i] > l) {
            sl = l;
            l = arr[i];
        } else if(arr[i] > sl && arr[i] != l) {
            sl = arr[i];
        }
    }

    return sl;
}

// check if arr is sorted
bool checkSorted(vector<int>& arr, int n) {
    for(int i = 1; i < n; i++) {
        if(arr[i] < arr[i - 1]) {
            return false;
        }
    }

    return true;
}

// check if the arr is sorted and rotated (1752) -----
bool isSortedAndRotated(vector<int>& arr, int n) {
    int count = 0;

    for(int i = 0; i < n; i++) {
        if(arr[i] > arr[(i + 1) % arr.size()]) {
            count++;
        }
        
        if(count > 1) return false;
    }

    return true;
}

// remove duplicates from sorted arr (26) (better soln (O(n) time and space))
int removeDup(vector<int>& arr) {
    unordered_set<int> st(arr.begin(), arr.end());

    return st.size();
}

// remove duplicates from sorted arr (26) (optimal) -----
int removeDupOptimal(vector<int>& arr, int n) {
    int i = 0;

    for(int j = 1; j < n; j++) {
        if(arr[j] != arr[i]) {
            arr[i + 1] = arr[j];
            i++;
        }
    }

    return i + 1;
}

// merge sorted array (88) (better soln)
void mergeArr(vector<int>& arr1, int m, vector<int>& arr2, int n) {
    int l = 0, r = 0;
    vector<int> temp;

    while(l < m && r < n) {
        if(arr1[l] <= arr2[r]) {
            temp.push_back(arr1[l]);
            l++;
        } else {
            temp.push_back(arr2[r]);
            r++;
        }
    }

    while(l < m) {
        temp.push_back(arr1[l]);
        l++;
    }

    while(r < n) {
        temp.push_back(arr2[r]);
        r++;
    }

    for(int i = 0; i < n; i++) {
        arr1[i] = temp[i];
    }
}

// merge sorted array (88) (optimal) -----
void mergeArrOptimal(vector<int>& arr1, int m, vector<int>& arr2, int n) {
    int l = m - 1;
    int r = n - 1;
    int k = m + n - 1;

    while(l >= 0 && r >= 0) {
        if(arr1[l] > arr2[r]) {
            arr1[k] = arr1[l];
            l--;
        } else {
            arr1[k] = arr2[r];
            r--;
        }
        k--;
    }

    while(r >= 0) {
        arr1[k] = arr2[r];
        r--;
        k--;
    }
}

// rotate array (189) (better soln)
void rotateArr(vector<int>& arr, int n, int k) {
    vector<int> temp(n);
    k = k % n; // very imp if the arr is [1] and the k is 10000

    for(int i = 0; i < k; i++) {
        temp[i] = arr[n - k + i];
    }
    for(int i = k; i < n; i++) {
        temp[i] = arr[i - k];
    }
    for(int i = 0; i < n; i++) {
        arr[i] = temp[i];
    }
}

// void array (189) (optimised) -----
void rotateArrOptimal(vector<int>& arr, int k, int n) {
    k = k % n;

    reverse(arr.begin(), arr.end());
    reverse(arr.begin(), arr.begin() + k);
    reverse(arr.begin() + k, arr.end());
}

// third max num (414)
int thirdMax(vector<int>& arr) {
    int firstmax = LLONG_MIN;
    int secondmax = LLONG_MIN;
    int thirdmax = LLONG_MIN;

    for(int num : arr) {
        // -----
        if(num == firstmax || num == secondmax || num == thirdmax) continue;

        if(num > firstmax) {
            thirdmax = secondmax;
            secondmax = firstmax;
            firstmax = num;
        } else if(num > secondmax) {
            thirdmax = secondmax;
            secondmax = num;
        } else if(num > thirdmax) {
            thirdmax = num;
        }
    }

    return thirdmax == LLONG_MAX ? firstmax : thirdmax;
}

// triangle (120) (incorrect approach and soln (not able to understand the que))
int minTotal(vector<vector<int>>& arr, int n) {
    int ans = 0;
    
    for(auto& num : arr) {
        int s = INT_MAX;
        for(int i = 0; i < n; i++) {
            if(num[i] < s) {
                s = num[i];
            }
        }
        ans += s;
    }
}

// most consecutive 1s (485)
int mostConsecutive(vector<int>& arr) {
    int count = 0;
    int maximum = 0;

    for(int i = 0; i < arr.size(); i++) {
        if(arr[i] == 1) {
            count++;
            maximum = max(count, maximum);
        } else {
            count = 0;
        }
    }
    return maximum;
}

// single number (136) (got the concept but i have to refer the code for xor formula)
int singleNo(vector<int>& arr) {
    int xorr = 0;
    for(int i = 0; i < arr.size(); i++) {
        xorr = xorr ^ arr[i];
    }

    return xorr;
}

// plus one (66) -----
vector<int> plusOne(vector<int>& arr, int n) {
    for(int i = n - 1; i >= 0; i--) {
        if(arr[i] < 9) {
            arr[i]++;
            return arr;
        }
        arr[i] = 0;
    }
    arr.insert(arr.begin(), 1);
    return arr;
}

// best time to buy and sell stock (121) (got the approach but was not able to figure out whole piece of code)
int bestTime(vector<int>& arr, int n) {
    int minimum = arr[0];
    int maxProfit = 0;

    for(int i = 0; i < n; i++) {
        int cost = arr[i] - minimum;
        maxProfit = max(maxProfit, cost);
        minimum = min(minimum, arr[i]);
    }

    return maxProfit;
}

// max subarr (53) -----
int maxSubArr(vector<int>& arr, int n) {
    int sum = 0;
    int maximum = INT_MIN;

    for(auto num : arr) {
        sum += num;
        maximum = max(maximum, sum);
        if(sum < 0) sum = 0;
    }

    return maximum;
}

// --- PENDING ---

// next permutation (31)
// re-arrange arr eles by sign (2149)
// subarr sum equals k (560)
