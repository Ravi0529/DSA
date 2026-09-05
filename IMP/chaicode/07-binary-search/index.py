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
