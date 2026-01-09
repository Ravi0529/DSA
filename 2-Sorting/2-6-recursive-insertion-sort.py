def insertion_sort_recursive(arr, n):
    if n <= 1:
        return

    insertion_sort_recursive(arr, n - 1)

    j = n - 2
    while j >= 0 and arr[j] > arr[j + 1]:
        arr[j], arr[j + 1] = arr[j + 1], arr[j]
        j -= 1

    return arr


def main():
    arr = [3, 45, 23, 21, 7]
    sorted_arr = insertion_sort_recursive(arr, len(arr))
    print(sorted_arr)


if __name__ == "__main__":
    main()
