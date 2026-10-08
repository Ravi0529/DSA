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
#include <numeric>

using namespace std;

// BEST TIME TO BUY AND SELL STOCK (optimal) --> O(n) time and O(1) space
int maxProfit(vector<int>& prices) {
    int minimum = prices[0];
    int maxProfit = 0;

    for (int i = 0; i < prices.size(); i++) {
        int cost = prices[i] - minimum;
        maxProfit = max(cost, maxProfit);
        minimum = min(prices[i], minimum);
    }

    return maxProfit;
}

// GAS STATION (optimal) --> O(n) time and O(1) space
int canCompleteCircuit(vector<int>& gas, vector<int>& cost) {
    int total = 0;
    int tank = 0;
    int start = 0;

    for (int i = 0; i < gas.size(); i++) {
        int dist = gas[i] - cost[i];
        total += dist;
        tank += dist;

        if (tank < 0) {
            start = i + 1;
            tank = 0;
        }
    }

    return total >= 0 ? start : -1;
}

// JUMP GAME (optimal) --> O(n) time and O(1) space
bool canJump(vector<int>& arr) {
    int farthest = 0;
    int n = arr.size();

    for (int i = 0; i < n; i++) {
        if (i > farthest) {
            return false;
        }

        farthest = max(farthest, i + arr[i]);

        if (farthest >= n - 1) {
            return true;
        }
    }

    return true;
}

// JUMP GAME II (optimal) --> O(n) time and O(1) space
int jump(vector<int>& arr) {
    int jumps = 0;
    int currEnd = 0;
    int farthest = 0;
    int n = arr.size();

    for (int i = 0; i < n - 1; i++) {
        farthest = max(farthest, i + arr[i]);

        if (i == currEnd) {
            jumps++;
            currEnd = farthest;

            if (currEnd >= n - 1) {
                break;
            }
        }
    }

    return jumps;
}

// PARTITION LABELS (optimal) --> O(n) time and O(1) space
vector<int> partitionLabels(string s) {
    int n = s.size();

    vector<int> last(26, 0);

    for (int i = 0; i < n; i++) {
        last[s[i] - 'a'] = i;
    }

    vector<int> sizes;

    int start = 0;
    int end = 0;

    for (int i = 0; i < n; i++) {
        end = max(end, end - start + 1);

        if (i == end) {
            sizes.push_back(end - start + 1);
            start = i + 1;
        }
    }

    return sizes;
}

int main() {
    // BEST TIME TO BUY AND SELL STOCK
    vector<int> prices = {7, 1, 5, 3, 6, 4};
    cout << "Max Profit: " << maxProfit(prices) << endl;

    // GAS STATION
    vector<int> gas = {1, 2, 3, 4, 5};
    vector<int> cost = {3, 4, 5, 1, 2};
    cout << "Starting Gas Station Index: " << canCompleteCircuit(gas, cost) << endl;

    // JUMP GAME
    vector<int> jumpGame = {2, 3, 1, 1, 4};
    cout << "Can Jump: " << (canJump(jumpGame) ? "Yes" : "No") << endl;

    // JUMP GAME II
    vector<int> jumpGameII = {2, 3, 1, 1, 4};
    cout << "Minimum Jumps: " << jump(jumpGameII) << endl;

    // PARTITION LABELS
    string s = "ababcbacadefegdehijhklij";
    vector<int> partitions = partitionLabels(s);
    cout << "Partition Sizes: ";
    for (int size : partitions) {
        cout << size << " ";
    }
    cout << endl;
}
