# TWO SUM 1 (Array is not sorted) (brute force) --> O(n^2) (#1)
def twoSum1(arr: list[int], target: int) -> list[int]:
    n: int = len(arr)

    for i in range(n - 1):
        for j in range(n):
            if arr[i] + arr[j] == target:
                return [i, j]
    return [-1, -1]


# TWO SUM 1 (Array is not sorted) (optimal) --> O(n) (#1)
def twoSum1Optimal(arr: list[int], target: int) -> list[int]:
    numMap: map = {}

    for i, num in enumerate(arr):
        complement = target - num

        if complement in numMap:
            return [numMap[complement], i]

        numMap[num] = i
    return [-1, -1]


# // TWO SUM 2 (Array is sorted) (brute force) --> O(n^2)
def twoSum2(arr: list[int], target: int) -> list[int]:
    n: int = len(arr)

    for i in range(n - 1):
        for j in range(n):
            if arr[i] + arr[j] == target:
                return [i + 1, j + 1]
    return [-1, -1]


# TWO SUM 2 (Array is sorted) (optimal) --> O(n)
def twoSum2Optimal(arr: list[int], target: int) -> list[int]:
    low: int = 0
    high: int = len(arr) - 1

    while low < high:
        if arr[low] + arr[high] == target:
            return [low + 1, high + 1]
        elif arr[low] + arr[high] < target:
            low += 1
        else:
            high -= 1
    return [-1, -1]


def main():
    # TWO SUM 1 (Array is not sorted)
    twoSum1arr: list[int] = [5, 4, 3, 12, 64, 23, 2]
    target1: int = 25
    twoSum1Index: list[int] = twoSum1Optimal(twoSum1arr, target1)
    print(twoSum1Index)

    # TWO SUM 2 (Array is sorted)
    twoSum2arr: list[int] = [1, 3, 4, 6, 8, 12, 34, 45]
    target2: int = 4
    twoSum2Index: list[int] = twoSum2Optimal(twoSum2arr, target2)
    print(twoSum2Index)


main()
