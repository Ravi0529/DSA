def bubble_sort(arr, n):
    for i in range(n - 1):
        for j in range(n - i - 1):
            if arr[j] > arr[j + 1]:
                arr[j], arr[j + 1] = arr[j + 1], arr[j]
    return arr


def main():
    arr = [4, 3, 6, 45, 24]
    sorted_arr = bubble_sort(arr, len(arr))
    print(sorted_arr)


if __name__ == "__main__":
    main()
