from bisect import bisect_right


# BINARY SEARCH (optimal) --> O(nlogn) time and O(1) space
def binary_search(arr, k):
    left = 0
    right = len(arr) - 1

    while left <= right:
        mid = left + (right - left) // 2
        if arr[mid] == k:
            return mid
        elif arr[mid] < k:
            left = mid + 1
        else:
            right = mid - 1

    return -1


# KOKO EATING BANANAS (optimal) --> O(nlogm) time and O(1) space
def min_eating_speed(piles, h):
    low = 1
    high = max(piles)
    ans = high

    while low <= high:
        mid = low + (high - low) // 2
        hours = sum((pile - 1) // mid + 1 for pile in piles)

        if hours <= h:
            ans = mid
            high = mid - 1
        else:
            low = mid + 1

    return ans


# SEARCH IN ROTATED SORTED ARRAY (optimal) --> O(logn) time and O(1) space
def search(arr, target):
    low = 0
    high = len(arr) - 1

    while low <= high:
        mid = low + (high - low) // 2

        if arr[mid] == target:
            return mid

        if arr[mid] >= arr[low]:
            if arr[low] <= target < arr[mid]:
                high = mid - 1
            else:
                low = mid + 1
        else:
            if arr[mid] < target <= arr[high]:
                low = mid + 1
            else:
                high = mid - 1

    return -1


# SEARCH INSERT POSITION (optimal) --> O(logn) time and O(1) space
def insert_search(arr, target):
    low = 0
    high = len(arr) - 1

    while low <= high:
        mid = low + (high - low) // 2

        if arr[mid] == target:
            return mid
        elif arr[mid] < target:
            low = mid + 1
        else:
            high = mid - 1

    return low


# PEAK INDEX IN A MOUNTAIN ARRAY (optimal) --> O(logn) time and O(1) space
def peak_index(arr):
    low = 0
    high = len(arr) - 1

    while low < high:
        mid = low + (high - low) // 2

        if arr[mid] < arr[mid + 1]:
            low = mid + 1
        else:
            high = mid

    return low


# MAXIMUM CANDIES ALLOCATED TO K CHILDREN (optimal) --> O(nlogm) time and O(1) space
def max_candies(candies, k):
    low = 1
    high = max(candies)
    ans = 0

    while low <= high:
        mid = low + (high - low) // 2
        total_children = sum(candy // mid for candy in candies)

        if total_children >= k:
            ans = mid
            low = mid + 1
        else:
            high = mid - 1

    return ans


# SEARCH IN A 2D MATRIX (optimal) --> O(log(m*n)) time and O(1) space
def matrixSearch(matrix, target):
    if not matrix or not matrix[0]:
        return False

    rows = len(matrix)
    cols = len(matrix[0])
    left = 0
    right = rows * cols - 1

    while left <= right:
        mid = left + (right - left) // 2
        mid_value = matrix[mid // cols][mid % cols]

        if mid_value == target:
            return True
        elif mid_value < target:
            left = mid + 1
        else:
            right = mid - 1

    return False


# SPLIT ARRAY LARGEST SUM (optimal) --> O(nlogm) time and O(1) space
def splitArr(arr, k):
    def can_split(mid):
        total = 0
        count = 1

        for num in arr:
            total += num
            if total > mid:
                total = num
                count += 1
                if count > k:
                    return False

        return True

    low = max(arr)
    high = sum(arr)
    ans = high

    while low <= high:
        mid = low + (high - low) // 2

        if can_split(mid):
            ans = mid
            high = mid - 1
        else:
            low = mid + 1

    return ans


# KTH SMALLEST ELEMENT IN A SORTED MATRIX (optimal) --> O(n log max-min) time and O(1) space
def kthSmallest(matrix, k):
    n = len(matrix)
    low = matrix[0][0]
    high = matrix[n - 1][n - 1]

    while low < high:
        mid = low + (high - low) // 2
        count = 0

        for i in range(n):
            count += bisect_right(matrix[i], mid)

        if count < k:
            low = mid + 1
        else:
            high = mid

    return low


# CAPACITY TO SHIP PACKAGES WITHIN D DAYS (optimal) --> O(nlogm) time and O(1) space
def getDays(weights, capacity):
    days = 1
    current_weight = 0

    for weight in weights:
        if current_weight + weight > capacity:
            days += 1
            current_weight = weight
        else:
            current_weight += weight

    return days


def shipWithinDays(weights, days):

    low = max(weights)
    high = sum(weights)

    while low <= high:
        mid = low + (high - low) // 2

        if getDays(weights, mid) <= days:
            high = mid - 1
        else:
            low = mid + 1

    return low


def main():
    # BINARY SEARCH
    bs = [1, 2, 3, 4, 5, 6]
    search = binary_search(bs, 5)
    print(search)

    # KOKO EATING BANANAS
    piles = [3, 6, 7, 11]
    h = 8
    speed = min_eating_speed(piles, h)
    print(speed)

    # SEARCH IN ROTATED SORTED ARRAY
    arr = [4, 5, 6, 7, 0, 1, 2]
    target = 0
    index = search(arr, target)
    print(index)

    # SEARCH INSERT POSITION
    insert_arr = [1, 3, 5, 6]
    insert_target = 5
    insert_index = insert_search(insert_arr, insert_target)
    print(insert_index)

    # PEAK INDEX IN A MOUNTAIN ARRAY
    mountain_arr = [0, 2, 1, 0]
    peak_index_result = peak_index(mountain_arr)
    print(peak_index_result)

    # MAXIMUM CANDIES ALLOCATED TO K CHILDREN
    candies = [5, 8, 6]
    k = 3
    max_candies_result = max_candies(candies, k)
    print(max_candies_result)

    # SEARCH IN A 2D MATRIX
    matrix = [[1, 3, 5, 7], [10, 11, 16, 20], [23, 30, 34, 60]]
    matrix_target = 3
    matrix_search_result = matrixSearch(matrix, matrix_target)
    print("Found" if matrix_search_result else "Not Found")

    # SPLIT ARRAY LARGEST SUM
    split_arr_input = [7, 2, 5, 10, 8]
    split_k = 2
    split_arr_result = splitArr(split_arr_input, split_k)
    print(split_arr_result)

    # KTH SMALLEST ELEMENT IN A SORTED MATRIX
    kth_matrix = [[1, 5, 9], [10, 11, 13], [12, 13, 15]]
    kth = 8
    kth_smallest_result = kthSmallest(kth_matrix, kth)
    print(kth_smallest_result)

    # CAPACITY TO SHIP PACKAGES WITHIN D DAYS
    ship_weights = [1, 2, 3, 4, 5, 6, 7, 8, 9, 10]
    ship_days = 5
    ship_capacity_result = shipWithinDays(ship_weights, ship_days)
    print(ship_capacity_result)
