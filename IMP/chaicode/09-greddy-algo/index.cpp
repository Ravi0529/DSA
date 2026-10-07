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

int main() {
    // BEST TIME TO BUY AND SELL STOCK
    vector<int> prices = {7, 1, 5, 3, 6, 4};
    cout << "Max Profit: " << maxProfit(prices) << endl;

    // GAS STATION
    vector<int> gas = {1, 2, 3, 4, 5};
    vector<int> cost = {3, 4, 5, 1, 2};
    cout << "Starting Gas Station Index: " << canCompleteCircuit(gas, cost) << endl;
}
