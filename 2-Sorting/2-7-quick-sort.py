def partition(arr, low, high):
    pivot = arr[low]

    i = low
    j = high

    while i < j:
        while arr[i] <= pivot and i <= high - 1:
            i += 1
        while arr[j] > pivot and j >= low + 1:
            j -= 1
        if i < j:
            arr[i], arr[j] = arr[j], arr[i]

    arr[low], arr[j] = arr[j], arr[low]
    return j


def quick_sort(arr, low, high):
    if low < high:
        pIndex = partition(arr, low, high)

        quick_sort(arr, low, pIndex - 1)
        quick_sort(arr, pIndex + 1, high)

    return arr


def main():
    arr = [88, 44, 2, 56, 5, 8]
    sorted_arr = quick_sort(arr, 0, len(arr) - 1)
    print(sorted_arr)


if __name__ == "__main__":
    main()
