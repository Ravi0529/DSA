#include <iostream>
#include <vector>
#include <cmath>
using namespace std;

// LINEAR SEARCH
int linearSearch(vector<int>& arr, int target) {
    int n = arr.size();
    // int n = sizeof(arr); // for simple array
    for (int i = 0; i < n; i++) {
        if (arr[i] == target) {
            return i;
        }
    }
    return -1;
}

// BINARY SEARCH
int binarySearch(vector<int>& arr, int target) {
    int n = arr.size();
    int low = 0;
    int high = n - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (arr[mid] == target) {
            return mid;
        } else if (arr[mid] > target) {
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }
    return -1;
}

// TWO CRYSTAL BALL PROBLEM
int twoCrystalBallProblem(vector<bool>& breaks) {
    int jumpAmount = sqrt(breaks.size());
    int i = jumpAmount;

    for(; i < breaks.size(); i += jumpAmount) {
        if (breaks[i]) {
            break;
        }
    }

    i -= jumpAmount;

    for (int j = 0; j < jumpAmount && i < breaks.size(); j++, i++) {
        if (breaks[i]) {
            return i;
        }
    }

    return -1;
}

// BUBBLE SORT
int bubbleSort(vector<int>& arr) {
    int n = arr.size();
    bool swapped;

    for (int i = 0; i < n - 1; i++) {
        swapped = false;

        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j+ 1] = temp;
                // swap(arr[j], arr[j + 1]);
                swapped = true;
            }
        }

        if (!swapped) {
            break;
        }
    }
}

// QUICK SORT
int partition(vector<int>& arr, int low, int high) {
    int pivot = arr[low];

    int i = low;
    int j = high;

    while (i < j) {
        while (arr[i] <= pivot && i <= high - 1) {
            i++;
        }
        while (arr[j] > pivot && j >= low + 1) {
            j--;
        }

        if (i < j) {
            swap(arr[i], arr[j]);
        }
    }

    swap(arr[low], arr[j]);
    return j;
}

int quickSort(vector<int>& arr, int low, int high) {
    if (low < high) {
        int pIndex = partition(arr, low, high);

        quickSort(arr, low, pIndex - 1);
        quickSort(arr, pIndex + 1, high);
    }
}

int main() {
    // LINEAR SEARCH
    vector<int> ls = {1, 4, 7, 6, 2};
    // int ls[5] = {1, 4, 7, 6, 2};
    int lsIndex = linearSearch(ls, 7);
    cout << lsIndex << endl;

    // BINARY SEARCH
    vector<int> bs = {1, 2, 4, 6, 7};
    int bsIndex = binarySearch(bs, 7);
    cout << bsIndex << endl;

    // TWO CRYSTAL BALL PROBLEM
    vector<bool> twoCrystalBall = {false, false, false, false, true, true, true, true, true};
    int breakIndex = twoCrystalBallProblem(twoCrystalBall);
    cout << breakIndex << endl;

    // BUBBLE SORT
    vector<int> bsort = {5, 4, 3, 2, 1};
    bubbleSort(bsort);
    for (int i = 0; i < bsort.size(); i++) {
        cout << bsort[i] << " ";
    }
    cout << endl;

    // QUICK SORT
    vector<int> qsort = {5, 4, 3, 2, 1};
    int n = qsort.size();
    quickSort(qsort, 0, n - 1);
    for (int i = 0; i < qsort.size(); i++) {
        cout << qsort[i] << " ";
    }
    cout << endl;
}
