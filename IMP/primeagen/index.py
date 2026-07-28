# LINEAR SEARCH
def linearSearch(arr: list[int], target: int) -> int:
    n: int = len(arr)
    for i in range(n):
        if arr[i] == target:
            return i
    return -1


# BINARY SEARCH
def binarySearch(arr: list[int], target: int) -> int:
    n: int = len(arr)
    low: int = 0
    high: int = n - 1

    while low <= high:
        mid: int = low + (high - low) // 2
        if arr[mid] == target:
            return mid
        elif arr[mid] > target:
            high = mid - 1
        else:
            low = mid + 1
    return -1


# TWO CRYSTAL BALL PROBLEM
import math


def twoCrystalBallProblem(breaks: list[bool]) -> int:
    jumpAmount: int = math.floor(math.sqrt(len(breaks)))
    # jumpAmount: int = int(len(breaks) ** 0.5)
    i: int = jumpAmount

    while i < len(breaks):
        if breaks[i]:
            break
        i += jumpAmount

    i -= jumpAmount

    for j in range(jumpAmount):
        if i >= len(breaks):
            break
        if breaks[i]:
            return i
        i += 1

    return -1


# BUBBLE SORT
def bubbleSort(arr: list[int]) -> None:
    n: int = len(arr)

    for i in range(n - 1):
        swapped = False

        for j in range(n - i - 1):
            if arr[j] > arr[j + 1]:
                arr[j], arr[j + 1] = arr[j + 1], arr[j]
                swapped = True

        if not swapped:
            break


def partition(arr: list[int], low: int, high: int) -> int:
    pivot: int = arr[low]

    i: int = low
    j: int = high

    while i < j:
        while arr[i] <= pivot and i <= high - 1:
            i += 1
        while arr[j] > pivot and i >= low + 1:
            j -= 1

        if i < j:
            arr[i], arr[j] = arr[j], arr[i]

    arr[low], arr[j] = arr[j], arr[low]
    return j


def quickSort(arr: list[int], low: int, high: int) -> None:
    if low < high:
        pIndex: int = partition(arr, low, high)

        quickSort(arr, low, pIndex - 1)
        quickSort(arr, pIndex + 1, high)


def main():
    # LINEAR SEARCH
    ls: list[int] = [1, 5, 7, 4, 8]
    lsIndex: int = linearSearch(ls, 4)
    print(lsIndex)

    # BINARY SEARCH
    bs: list[int] = [1, 4, 7, 8, 9]
    bsIndex: int = binarySearch(bs, 8)
    print(bsIndex)

    # TWO CRYSTAL BALL PROBLEM
    twoCrystalBall: list[bool] = [
        False,
        False,
        False,
        False,
        True,
        True,
        True,
        True,
        True,
    ]
    ballBreakingIndex: int = twoCrystalBallProblem(twoCrystalBall)
    print(ballBreakingIndex)

    # BUBBLE SORT
    bsort: list[int] = [5, 4, 3, 2, 1]
    bubbleSort(bsort)
    print(bsort)

    # QUICK SORT
    qsort: list[int] = [5, 4, 3, 2, 1]
    quickSort(qsort)
    print(qsort)


main()
