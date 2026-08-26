import heapq


# KTH LARGEST ELEMENT IN AN ARRAY (brute force) --> O(nlogn) time and O(1) space
def findKthLargest(arr: list[int], k: int) -> int:
    n: int = len(arr)
    arr.sorted()
    return arr[n - k]


# KTH LARGEST ELEMENT IN AN ARRAY (optimal) --> O(nlogk) time and O(k) space
def findKthLargestOptimal(arr: list[int], k: int) -> int:
    minHeap = []

    for x in arr:
        if len(minHeap) < k:
            heapq.heappush(minHeap, x)
        elif x > minHeap[0]:
            heapq.heappushpop(minHeap, x)

    return minHeap[0]


def main():
    # KTH LARGEST ELEMENT IN AN ARRAY
    arr = [3, 2, 1, 5, 6, 4]
    k = 2

    print(findKthLargest(arr, k))  # Output: 5
    print(findKthLargestOptimal(arr, k))  # Output: 5


main()
