# MAXIMUM AVERAGE SUBARRAY I (brute force) --> O(n.k) time and O(1) space
def findMaxAverage0(arr: list[int], k: int) -> float:
    maxAvg = float("-inf")
    n: int = len(arr)

    for i in range(n - k + 1):
        sum = 0
        for j in range(i, i + k):
            sum += arr[j]

        currSum: float = sum / k
        maxAvg = max(maxAvg, currSum)

    return maxAvg


# MAXIMUM AVERAGE SUBARRAY I (optimal) --> O(n) time and O(1) space
def findMaxAverage(arr: list[int], k: int) -> float:
    currSum: float = 0
    for i in range(k):
        currSum += arr[i]

    maxSum: float = currSum
    for i in range(k, len(arr)):
        currSum += arr[i] - arr[i - k]
        maxSum = max(currSum, maxSum)

    return maxSum / k


def main():
    # MAXIMUM AVERAGE SUBARRAY I
    arrRange: list[int] = [1, 12, -5, -6, 50, 3]
    k: int = 4
    maxAvg: float = findMaxAverage(arrRange, k)
    print(maxAvg)


main()
