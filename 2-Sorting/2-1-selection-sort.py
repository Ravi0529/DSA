def selection_sort(arr, n):
    for i in range(n - 1):
        min_id = i
        for j in range(i + 1, n):
            if arr[j] < arr[min_id]:
                min_id = j

        arr[min_id], arr[i] = arr[i], arr[min_id]
    return arr


def main():
    arr = [5, 6, 23, 1, 4, 67]
    sorted_arr = selection_sort(arr, len(arr))
    print(sorted_arr)


if __name__ == "__main__":
    main()
