# BEST TIME TO BUY AND SELL STOCKS (optimal) --> O(n) time and O(1) space
def maxProfit(prices):
    min_price = float("inf")
    max_profit = 0

    for price in prices:
        if price < min_price:
            min_price = price
        elif price - min_price > max_profit:
            max_profit = price - min_price

    return max_profit


# GAS STATION (optimal) --> O(n) time and O(1) space
def canCompleteCircuit(gas, cost):
    total = 0
    tank = 0
    start = 0

    for i in range(len(gas)):
        dist = gas[i] - cost[i]
        total += dist
        tank += dist

        if tank < 0:
            start = i + 1
            tank = 0

    return start if total >= 0 else -1


def main():
    # BEST TIME TO BUY AND SELL STOCK
    prices = [7, 1, 5, 3, 6, 4]
    print("Max Profit:", maxProfit(prices))

    # GAS STATION
    gas = [1, 2, 3, 4, 5]
    cost = [3, 4, 5, 1, 2]
    print("Starting Gas Station Index:", canCompleteCircuit(gas, cost))


main()
