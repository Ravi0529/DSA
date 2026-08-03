# TWO SUM
def twoSum(arr: list[int], target: int) -> list[int]:
    numMap: map = {}

    for i, num in enumerate(arr):
        complement: int = target - num

        if complement in numMap:
            return [numMap[complement], i]

        numMap[num] = i
    return [-1, -1]


# CONTAINS DUPLICATE (brute force) --> O(n^2) time and O(1) space
def containsDuplicate0(arr: list[int]) -> bool:
    n: int = len(arr)

    for i in range(n - 1):
        for j in range(i + 1, n):
            if arr[i] == arr[j]:
                return True
    return False


# CONTAINS DUPLICATE (optimal) --> O(n) time and O(n) space
def containsDuplicate1(arr: list[int]) -> bool:
    seen: set = ()

    for i in range(len(arr)):
        if arr[i] in seen:
            return True
        seen.add(arr[i])
    return False


# CONTAINS DUPLICATE (more optimal) --> O(n) time and O(1) space
def containsDuplicate(arr: list[int]) -> bool:
    sorted(arr)
    for i in range(len(arr) - 1):
        if arr[i] == arr[i + 1]:
            return True

    return False


# VALID ANAGRAM (optimal) --> O(n)
def isAnagram(s: str, t: str) -> bool:
    if len(s) != len(t):
        return False

    freq: list[int] = [0] * 26

    for i in range(len(s)):
        freq[ord(s[i]) - ord("a")] += 1
        freq[ord(t[i]) - ord("a")] -= 1

    for count in freq:
        if count != 0:
            return False

    return True


def main():
    # TWO SUM
    twoSumArr: list[int] = [5, 4, 3, 12, 64, 23, 2]
    target: int = 4
    twoSumIndex: list[int] = twoSum(twoSumArr, target)
    print(twoSumIndex)

    # CONTAINS DUPLICATE
    findDuplicate: list[int] = [1, 4, 4, 2, 5]
    duplicate: bool = containsDuplicate(findDuplicate)
    print(duplicate)

    # VALID ANAGRAM
    s: str = "anagram"
    t: str = "nagaram"
    isAnagramValid: bool = isAnagram(s, t)
    print(isAnagramValid)


main()
