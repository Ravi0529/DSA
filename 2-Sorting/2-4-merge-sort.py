def merge(arr, low, mid, high):
    temp = []
    left = low
    right = mid + 1

    while left <= mid and right <= high:
        if arr[left] <= arr[right]:
            temp.append(arr[left])
            left += 1
        else:
            temp.append(arr[right])
            right += 1

    while left <= mid:
        temp.append(arr[left])
        left += 1

    while right <= high:
        temp.append(arr[right])
        right += 1

    for i in range(low, high + 1):
        arr[i] = temp[i - low]


def merge_sort(arr, low, high):
    if low >= high:
        return 0

    mid = (low + high) // 2
    merge_sort(arr, low, mid)  # divide
    merge_sort(arr, mid + 1, high)  # divide

    merge(arr, low, mid, high)  # merge
    return arr


def main():
    arr = [3, 5, 34, 7, 31, 67]
    sorted_arr = merge_sort(arr, 0, len(arr) - 1)
    print(sorted_arr)


if __name__ == "__main__":
    main()
