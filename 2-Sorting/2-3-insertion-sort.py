def insertion_sort(arr, n):
    for i in range(n):
        j = i
        while j > 0 and arr[j - 1] > arr[j]:
            arr[j - 1], arr[j] = arr[j], arr[j - 1]
            j -= 1
    return arr


def main():
    arr = [5, 3, 78, 24, 35]
    sorted_arr = insertion_sort(arr, len(arr))
    print(sorted_arr)


if __name__ == "__main__":
    main()
