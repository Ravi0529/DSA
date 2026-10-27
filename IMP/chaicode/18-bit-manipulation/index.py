# SINGLE NUMBER (optimal) --> O(n) time and O(1) space
def single_number(arr: list[int]) -> int:
    n: int = len(arr)
    xorr: int = 0

    for i in range(n):
        xorr = xorr ^ arr[i]

    return xorr


# NUMBER OF 1 BITS (optimal) --> O(n) time and O(1) space
def hamming_weight(n: int) -> int:
    count: int = 0

    while n != 0:
        n &= n - 1
        count += 1

    return count


# MISSING NUMBER (optimal) --> O(n) time and O(1) space
def missing_number(arr: list[int]) -> int:
    n: int = len(arr)
    xor1: int = 0
    xor2: int = 0

    for i in range(n):
        xor1 ^= arr[i]
        xor2 ^= i + 1

    return xor1 ^ xor2


def main():
    # SINGLE NUMBER
    single_number_arr = [2, 2, 1]
    single_number_result: int = single_number(single_number_arr)
    print(single_number_result)

    # NUMBER OF 1 BITS
    number: int = 11
    oneBitResult: int = hamming_weight(number)
    print(oneBitResult)

    # MISSING NUMBER
    missing_number_arr = [3, 0, 1]
    missing_number_result: int = missing_number(missing_number_arr)
    print(missing_number_result)


main()
