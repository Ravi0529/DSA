import heapq

ListNode = list[int]  # Type alias for a list of integers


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


# K CLOSEST POINTS TO ORIGIN (optimal (USING HEAP)) --> O(nlogk) time and O(k) space
def kClosest(points: list[list[int]], k: int) -> list[list[int]]:
    maxHeap = []

    for point in points:
        distSquared = point[0] ** 2 + point[1] ** 2

        if len(maxHeap) < k:
            heapq.heappush(maxHeap, (-distSquared, point))
        elif distSquared < -maxHeap[0][0]:
            heapq.heapreplace(maxHeap, (-distSquared, point))

    return [point for _, point in maxHeap]


# K CLOSEST POINTS TO ORIGIN (optimal (USING QUICK SELECT)) --> O(n) time and O(1) space
def kClosestQuickSelect(points: list[list[int]], k: int) -> list[list[int]]:
    def partition(left: int, right: int, pivot_index: int) -> int:
        pivot_distance = points[pivot_index][0] ** 2 + points[pivot_index][1] ** 2
        points[pivot_index], points[right] = points[right], points[pivot_index]
        store_index = left

        for i in range(left, right):
            if points[i][0] ** 2 + points[i][1] ** 2 < pivot_distance:
                points[store_index], points[i] = points[i], points[store_index]
                store_index += 1

        points[right], points[store_index] = points[store_index], points[right]
        return store_index

    left, right = 0, len(points) - 1
    while True:
        pivot_index = partition(left, right, left)
        if pivot_index == k:
            break
        elif pivot_index < k:
            left = pivot_index + 1
        else:
            right = pivot_index - 1

    return points[:k]


# FIND K CLOSEST ELEMENTS (optimal(USING HEAP)) --> O(nlogk) time and O(k) space
def findClosestElements(arr: list[int], k: int, x: int) -> list[int]:
    maxHeap = []

    for num in arr:
        diff = abs(num - x)

        if len(maxHeap) < k:
            heapq.heappush(maxHeap, (-diff, -num))
        elif diff < -maxHeap[0][0]:
            heapq.heappop(maxHeap)
            heapq.heappush(maxHeap, (-diff, -num))

    return sorted([-num for _, num in maxHeap])


# FIND K CLOSEST ELEMENTS (optimal(USING TWO POINTERS)) --> O(n) time and O(1) space
def findClosestElementsTwoPointers(arr: list[int], k: int, x: int) -> list[int]:
    left, right = 0, len(arr) - 1

    while right - left >= k:
        if abs(arr[left] - x) > abs(arr[right] - x):
            left += 1
        else:
            right -= 1

    return arr[left : right + 1]


# FIND K CLOSEST ELEMENTS (optimal(USING BINARY SEARCH)) --> O(log(n-k)+k) time and O(1) space
def findClosestElementsBinarySearch(arr: list[int], k: int, x: int) -> list[int]:
    left, right = 0, len(arr) - k

    while left < right:
        mid = (left + right) // 2
        if x - arr[mid] > arr[mid + k] - x:
            left = mid + 1
        else:
            right = mid

    return arr[left : left + k]


# MERGE K SORTED LISTS (optimal) --> O(nlogk) time and O(k) space
class Solution:
    def mergeKLists(self, lists: list[ListNode]) -> ListNode:
        minHeap = []

        for i in range(len(lists)):
            if lists[i]:
                heapq.heappush(minHeap, (lists[i][0], i))

        dummy = []
        current = dummy

        while minHeap:
            val, idx = heapq.heappop(minHeap)
            current.append(val)
            current = current[1:]

            if lists[idx][1:]:
                lists[idx] = lists[idx][1:]
                heapq.heappush(minHeap, (lists[idx][0], idx))

        return dummy


def main():
    # KTH LARGEST ELEMENT IN AN ARRAY
    arr = [3, 2, 1, 5, 6, 4]
    k = 2

    print(findKthLargest(arr, k))  # Output: 5
    print(findKthLargestOptimal(arr, k))  # Output: 5

    # K CLOSEST POINTS TO ORIGIN
    points = [[1, 3], [-2, 2], [5, 8], [0, 1]]
    k = 2

    print(kClosest(points, k))  # Output: [[-2, 2], [0, 1]]
    print(kClosestQuickSelect(points, k))  # Output: [[-2, 2], [0, 1]]

    # FIND K CLOSEST ELEMENTS
    arr = [1, 2, 3, 4, 5]
    k = 4
    x = 3

    print(findClosestElements(arr, k, x))  # Output: [1, 2, 3, 4]
    print(findClosestElementsTwoPointers(arr, k, x))  # Output: [1, 2, 3, 4]
    print(findClosestElementsBinarySearch(arr, k, x))  # Output: [1, 2, 3, 4]

    # MERGE K SORTED LISTS
    lists = [[1, 4, 5], [1, 3, 4], [2, 6]]
    solution = Solution()
    merged_list = solution.mergeKLists(lists)
    print(merged_list)  # Output: [1, 1, 2, 3, 4, 4, 5, 6]


main()
