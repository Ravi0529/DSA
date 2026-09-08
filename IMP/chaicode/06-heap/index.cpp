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
using namespace std;

struct ListNode {
    int val;
    ListNode *next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode *next) : val(x), next(next) {}
};

// KTH LARGEST ELEMENT IN AN ARRAY (brute force) --> O(nlogn) time and O(1) space
int findKthLargest(vector<int>& arr, int k) {
    int n = arr.size();
    sort(arr.begin(), arr.end());
    return arr[n - k];
}

// KTH LARGEST ELEMENT IN AN ARRAY (optimal) --> O(nlogk) time and O(k) space
int findKthLargestOptimal(vector<int>& arr, int k) {
    priority_queue<int, vector<int>, greater<int>> minHeap;

    for (int x : arr) {
        if (minHeap.size() < k) {
            minHeap.push(x);
        } else if (x > minHeap.top()) {
            minHeap.pop();
            minHeap.push(x);
        }
    }

    return minHeap.top();
}

// K CLOSEST POINTS TO ORIGIN (optimal (USING HEAP)) --> O(nlogk) time and O(k) space
vector<vector<int>> kClosest(vector<vector<int>>& points, int k) {
    priority_queue<pair<int, vector<int>>> maxHeap;

    for (const auto& point : points) {
        int distSquared = point[0] * point[0] + point[1] * point[1];

        if (maxHeap.size() < k) {
            maxHeap.push({distSquared, point});
        } else if (distSquared < maxHeap.top().first) {
            maxHeap.pop();
            maxHeap.push({distSquared, point});
        }
    }

    vector<vector<int>> result;
    while (!maxHeap.empty()) {
        result.push_back(maxHeap.top().second);
        maxHeap.pop();
    }

    return result;
}

// K CLOSEST POINTS TO ORIGIN (optimal) --> O(n) time avg, can go upto O(n^2) and O(1) space (kinda cheat code)
vector<vector<int>> kClosestCheatCode(vector<vector<int>>& points, int k) {
    nth_element(points.begin(), points.begin() + k, points.end(), [](const vector<int>& a, const vector<int>& b) {
        return (a[0] * a[0] + a[1] * a[1]) < (b[0] * b[0] + b[1] * b[1]);
    });

    return vector<vector<int>> (points.begin(), points.begin() + k);
}

// FIND K CLOSEST ELEMENTS (optimal(USING HEAP)) --> O(nlogk) time and O(k) space
vector<int> findClosestElements(vector<int>& arr, int k, int x) {
    priority_queue<pair<int, int>> maxHeap;

    for (int num : arr) {
        int dist = abs(num - x);

        if (maxHeap.size() < k) {
            maxHeap.push({dist, num});
        } else if (dist < maxHeap.top().first) {
            maxHeap.pop();
            maxHeap.push({dist, num});
        }
    }

    vector<int> ans;
    while (!maxHeap.empty()) {
        ans.push_back(maxHeap.top().second);
        maxHeap.pop();
    }

    sort(ans.begin(), ans.end());

    return ans;
}

// FIND K CLOSEST ELEMENTS (optimal(USING TWO POINTERS)) --> O(n) time and O(1) space
vector<int> findClosestElementsTwoPointers(vector<int>& arr, int k, int x) {
    int left = 0;
    int right = arr.size() - 1;

    while (right - left >= k) {
        if (abs(arr[left] - x) > abs(arr[right] - x)) {
            left++;
        } else {
            right--;
        }
    }

    return vector<int>(arr.begin() + left, arr.begin() + right + 1);
}

// FIND K CLOSEST ELEMENTS (optimal(USING BINARY SEARCH)) --> O(log(n-k)+k) time and O(1) space
vector<int> findClosestElementsBS(vector<int>& arr, int k, int x) {
    int left = 0;
    int right = arr.size() - k;

    while(left < right) {
        int mid = left + (right - left) / 2;

        if (x - arr[mid] > arr[mid + k] - x) {
            left = mid + 1;
        } else {
            right = mid;
        }
    }

    return vector<int> (arr.begin() + left, arr.begin() + left + k);
}

// MERGE K SORTED LISTS (optimal) --> O(nlogk) time and O(k) space
class Solution {
    struct CompareNode {
        bool operator()(ListNode* const& p1, ListNode* const& p2) {
            return p1->val > p2-> val;
        }
    };

public:
    ListNode* mergeKLists(vector<ListNode*>& lists) {
        priority_queue<ListNode*, vector<ListNode*>, CompareNode> minHeap;

        for (ListNode* head : lists) {
            if (head != nullptr) {
                minHeap.push(head);
            }
        }

        ListNode dummy(0);
        ListNode* tail = &dummy;

        while (!minHeap.empty()) {
            ListNode* smallest = minHeap.top();
            minHeap.pop();

            tail->next = smallest;
            tail = tail->next;

            if (smallest->next != nullptr) {
                minHeap.push(smallest->next);
            }
        }

        return dummy.next;
    }
};

// FIND MEDIAN FROM DATA STREAM (optimal) --> O(logn) time and O(n) space
class MedianFinder {
private:
    priority_queue<int> leftHeap;
    priority_queue<int, vector<int>, greater<int>> rightHeap;
public:
    MedianFinder() {}
    
    void addNum(int num) {
        leftHeap.push(num);

        rightHeap.push(leftHeap.top());
        leftHeap.pop();

        if (leftHeap.size() < rightHeap.size()) {
            leftHeap.push(rightHeap.top());
            rightHeap.pop();
        }
    }
    
    double findMedian() {
        if (leftHeap.size() > rightHeap.size()) {
            return leftHeap.top();
        } else {
            return (leftHeap.top() + rightHeap.top()) / 2.0;
        }
    }
};

// TASK SCHEDULER (optimal) --> O(n) where "n" is the total number of tasks. The heap operations are bounded by O(log26) which is O(1) constant time, because there are only 26 uppercase English letters.
int leastInterval(vector<char>& tasks, int n) {
    unordered_map<char, int> counts;
    for(char task : tasks) {
        counts[task]++;
    }

    priority_queue<int> maxHeap;
    for(auto& pair : counts) {
        maxHeap.push(pair.second);
    }

    queue<pair<int, int>> cooldown;
    int time = 0;

    while(!maxHeap.empty() || !cooldown.empty()) {
        time++;

        if(!maxHeap.empty()) {
            int count = maxHeap.top();
            maxHeap.pop();
            count--;

            if(count > 0) {
                cooldown.push({count, time + n});
            }
        }

        if(!cooldown.empty() && cooldown.front().second == time) {
            maxHeap.push(cooldown.front().first);
            cooldown.pop();
        }
    }

    return time;
}

// RELATIVE RANKS (optimal) --> O(nlogn) time and O(n) space
vector<string> relativeRanks(vector<int>& score) {
    int n = score.size();
    priority_queue<pair<int, int>> pq;

    for (int i = 0; i < n; ++i) {
        pq.push({score[i], i});
    }

    vector<string> ranks(n);
    for (int place = 0; place < n; place++) {
        int who = pq.top().second;
        pq.pop();

        if (place == 0) {
            ranks[who] = "Gold Medal";
        } else if (place == 1) {
            ranks[who] = "Silver Medal";
        } else if (place == 2) {
            ranks[who] = "Bronze Medal";
        } else {
            ranks[who] = to_string(place + 1);
        }
    }

    return ranks;
}

int main() {
    // KTH LARGEST ELEMENT IN AN ARRAY
    vector<int> arr = {3, 2, 1, 5, 6, 4};
    int k = 2;

    cout << "Kth largest element (brute force): " << findKthLargest(arr, k) << endl;

    cout << "Kth largest element (optimal): " << findKthLargestOptimal(arr, k) << endl;

    // K CLOSEST POINTS TO ORIGIN
    vector<vector<int>> points = {{3, 3}, {5, -1}, {-2, 4}};
    int kPoints = 2;

    vector<vector<int>> closestPoints = kClosest(points, kPoints);
    cout << "K closest points to origin:" << endl;
    for (const auto& point : closestPoints) {
        cout << "[" << point[0] << ", " << point[1] << "]" << endl;
    }

    vector<vector<int>> closestPointsCheatCode = kClosestCheatCode(points, kPoints);
    cout << "K closest points to origin (cheat code):" << endl;

    for (const auto& point : closestPointsCheatCode) {
        cout << "[" << point[0] << ", " << point[1] << "]" << endl;
    }

    // FIND K CLOSEST ELEMENTS
    vector<int> arr2 = {1, 2, 3, 4, 5};
    int kElements = 4;
    int x = 3;

    vector<int> closestElements = findClosestElements(arr2, kElements, x);
    cout << "K closest elements to " << x << ":" << endl;
    for (int num : closestElements) {
        cout << num << " ";
    }
    cout << endl;

    vector<int> closestElementsTwoPointers = findClosestElementsTwoPointers(arr2, kElements, x);
    cout << "K closest elements to " << x << " (two pointers):" << endl;
    for (int num : closestElementsTwoPointers) {
        cout << num << " ";
    }
    cout << endl;

    vector<int> closestElementsBS = findClosestElementsBS(arr2, kElements, x);
    cout << "K closest elements to " << x << " (binary search):" << endl;
    for (int num : closestElementsBS) {
        cout << num << " ";
    }
    cout << endl;

    // MERGE K SORTED LISTS
    ListNode* list1 = new ListNode(1, new ListNode(4, new ListNode(5)));
    ListNode* list2 = new ListNode(1, new ListNode(3, new ListNode(4)));
    ListNode* list3 = new ListNode(2, new ListNode(6));

    vector<ListNode*> lists = {list1, list2, list3};
    Solution solution;
    ListNode* mergedList = solution.mergeKLists(lists);
    cout << "Merged K sorted lists:" << endl;
    while (mergedList != nullptr) {
        cout << mergedList->val << " ";
        mergedList = mergedList->next;
    }
    cout << endl;

    // FIND MEDIAN FROM DATA STREAM
    MedianFinder medianFinder;
    medianFinder.addNum(1);
    medianFinder.addNum(2);
    cout << "Median after adding 1 and 2: " << medianFinder.findMedian() << endl; // Output: 1.5
    medianFinder.addNum(3);
    cout << "Median after adding 3: " << medianFinder.findMedian() << endl; // Output: 2.0

    // TASK SCHEDULER
    vector<char> tasks = {'A', 'A', 'A', 'B', 'B', 'B'};
    int nCooldown = 2;

    cout << "Least interval to finish all tasks: " << leastInterval(tasks, nCooldown) << endl; // Output: 8

    // RELATIVE RANKS
    vector<int> scores = {10, 3, 8, 9, 4};
    vector<string> ranks = relativeRanks(scores);
    cout << "Relative ranks:" << endl;
    for (const string& rank : ranks) {
        cout << rank << " ";
    }
    cout << endl;
}
