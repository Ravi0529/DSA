def bubble_sort_recursive(arr, n):
    if n == 1:
        return

    for i in range(n - 1):
        if arr[i] > arr[i + 1]:
            arr[i], arr[i + 1] = arr[i + 1], arr[i]

    bubble_sort_recursive(arr, n - 1)
    return arr


def main():
    arr = [5, 3, 66, 23, 68, 35]
    sorted_arr = bubble_sort_recursive(arr, len(arr))
    print(sorted_arr)


if __name__ == "__main__":
    main()
