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


# JUMP GAME (optimal) --> O(n) time and O(1) space
def canJump(nums):
    max_reachable = 0

    for i in range(len(nums)):
        if i > max_reachable:
            return False
        max_reachable = max(max_reachable, i + nums[i])

    return True


# JUMP GAME II (optimal) --> O(n) time and O(1) space
def jump(nums):
    jumps = 0
    curr_end = 0
    farthest = 0

    for i in range(len(nums) - 1):
        farthest = max(farthest, i + nums[i])

        if i == curr_end:
            jumps += 1
            curr_end = farthest

            if curr_end >= len(nums) - 1:
                break

    return jumps


# PARTITION LABELS (optimal) --> O(n) time and O(1) space
def partitionLabels(s):
    last = {c: i for i, c in enumerate(s)}
    partitions = []
    start = end = 0

    for i, c in enumerate(s):
        end = max(end, last[c])

        if i == end:
            partitions.append(end - start + 1)
            start = i + 1

    return partitions


def main():
    # BEST TIME TO BUY AND SELL STOCK
    prices = [7, 1, 5, 3, 6, 4]
    print("Max Profit:", maxProfit(prices))

    # GAS STATION
    gas = [1, 2, 3, 4, 5]
    cost = [3, 4, 5, 1, 2]
    print("Starting Gas Station Index:", canCompleteCircuit(gas, cost))

    # JUMP GAME
    nums = [2, 3, 1, 1, 4]
    print("Can Jump:", canJump(nums))

    # JUMP GAME II
    nums = [2, 3, 1, 1, 4]
    print("Minimum Jumps:", jump(nums))

    # PARTITION LABELS
    s = "ababcbacadefegdehijhklij"
    print("Partition Labels:", partitionLabels(s))


main()
