# TWO SUM 1 (Array is not sorted) (brute force) --> O(n^2) (#1)
def twoSum1(arr: list[int], target: int) -> list[int]:
    n: int = len(arr)

    for i in range(n - 1):
        for j in range(n):
            if arr[i] + arr[j] == target:
                return [i, j]
    return [-1, -1]


# TWO SUM 1 (Array is not sorted) (optimal) --> O(n) (#1)
def twoSum1Optimal(arr: list[int], target: int) -> list[int]:
    numMap: map = {}

    for i, num in enumerate(arr):
        complement = target - num

        if complement in numMap:
            return [numMap[complement], i]

        numMap[num] = i
    return [-1, -1]


# // TWO SUM 2 (Array is sorted) (brute force) --> O(n^2)
def twoSum2(arr: list[int], target: int) -> list[int]:
    n: int = len(arr)

    for i in range(n - 1):
        for j in range(n):
            if arr[i] + arr[j] == target:
                return [i + 1, j + 1]
    return [-1, -1]


# TWO SUM 2 (Array is sorted) (optimal) --> O(n)
def twoSum2Optimal(arr: list[int], target: int) -> list[int]:
    low: int = 0
    high: int = len(arr) - 1

    while low < high:
        if arr[low] + arr[high] == target:
            return [low + 1, high + 1]
        elif arr[low] + arr[high] < target:
            low += 1
        else:
            high -= 1
    return [-1, -1]


# VALID PALINDROME (string - removing all non-alphanumeric chars)
# BRUTE FORCE APPROACH? --> remove all non-alphanumeric chars, rev the string and check both the strings are identical or not --> O(n) both time and "SPACE"
# OPTIMAL APPROACH? --> Two pointers --> O(n) time and O(1) "SPACE"


# using 2 pointers --> still O(n) space
def isValidPalindrome0(str: str) -> bool:
    chars = []

    for ch in str:
        if ch.isalpha():
            chars.append(ch.lower())
        elif ch.isdigit():
            chars.append(ch)

    newS = "".join(chars)

    left: int = 0
    right: int = len(str) - 1

    while left < right:
        if newS[left] != newS[right]:
            return False
        left += 1
        right -= 1

    return True


# using 2 pointers --> O(1) space
def isValidPalindrome(str: str) -> bool:
    left: int = 0
    right: int = len(str) - 1

    while left < right:
        while left < right and not str[left].isalnum():
            left += 1

        while left < right and not str[right].isalnum():
            right -= 1

        if str[left].lower() != str[right].lower():
            return False

        left += 1
        right += 1

    return True


# 3Sum (brute force) --> O(n^3) time and O(k) space
def threeSum0(arr: list[int]) -> list[list[int]]:
    uniqueTriplet = set()
    n: int = len(arr)

    for i in range(n - 2):
        for j in range(i + 1, n - 1):
            for k in range(j + 1, n):
                if arr[i] + arr[j] + arr[k] == 0:
                    triplet = tuple(sorted(arr[i], arr[j], arr[k]))
                    uniqueTriplet.add(triplet)
    return [list(triplet) for triplet in uniqueTriplet]


# 3Sum (optimal) --> O(n^2) time and O(1) space
def threeSum(arr: list[int]) -> list[list[int]]:
    arr.sort()
    result: list[list[int]] = []
    n: int = len(arr)

    for i in range(n - 2):
        if i > 0 and arr[i] == arr[i - 1]:
            continue

        left: int = i + 1
        right: int = n - 1

        while left < right:
            total: int = arr[i] + arr[left] + arr[right]

            if total == 0:
                result.append(total)
                left += 1
                right -= 1

                while left < right and arr[left] == arr[left - 1]:
                    left += 1
                while left < right and arr[right] == arr[right + 1]:
                    right -= 1
            elif total < 0:
                left += 1
            else:
                right -= 1

    return result


# CONTAINER WITH MOST WATER (brute force) --> O(n^2)
def maxArea0(arr: list[int]) -> int:
    max: int = 0
    n: int = len(arr)
    for i in range(n - 1):
        for j in range(i + 1, n):
            area: int = (j - 1) * min(arr[i], arr[j])
            if area > max:
                max = area
    return max


# CONTAINER WITH MOST WATER (optimal) --> O(n)
def maxArea(arr: list[int]) -> int:
    maxResult: int = 0
    left: int = 0
    right: int = len(arr) - 1

    while left < right:
        area: int = (right - left) * min(arr[left], arr[right])
        maxResult = max(area, maxResult)

        if arr[left] <= arr[right]:
            left += 1
        else:
            right -= 1
    return maxResult


# VALID TRIANGLE NUMBER (brute force) --> O(n^3)
def triangleNumber0(arr: list[int]) -> int:
    n: int = len(arr)
    count: int = 0

    for i in range(n - 2):
        for j in range(i + 1, n - 1):
            for k in range(j + 1, n):
                if arr[i] + arr[j] > arr[k]:
                    count += 1
    return count


# VALID TRIANGLE NUMBER (optimal) --> O(n^2)
def triangleNumber(arr: list[int]) -> int:
    sorted(arr)
    n: int = len(arr)
    count: int = 0

    for k in range(n - 1, 1, -1):
        left: int = 0
        right: int = k - 1

        while left < right:
            if arr[left] + arr[right] > arr[k]:
                count += right - left
                right -= 1
            else:
                left += 1

    return count


# MOVE ZEROES (brute force) --> O(n) time and O(n) space
def moveZeroes0(arr: list[int]) -> int:
    n: int = len(arr)
    aux: list[int] = [0] * n
    write: int = 0

    for i in range(n):
        if arr[i] != 0:
            aux[write] = arr[i]
            write += 1

    arr[:] = aux


# MOVE ZEROES (optimal) --> O(n) time and O(1) space
def moveZeroes(arr: list[int]) -> None:
    slow: int = 0

    for fast in range(0, len(arr)):
        if arr[fast] is not 0:
            arr[slow], arr[fast] = arr[fast], arr[slow]
            slow += 1


# SORT COLORS (brute force) --> O(n) time and O(1) space
# counting sort - here we use to count the number of 0's, 1's and 2's and then in second loop just add(update) the number of 0's, 1's and 2's on their right position in the array

# SORT COLORS (better) --> O(n) time and O(1) space
# two pass swap - here firstly count the number of 0's in the array(store then in a variable let say "write") and swap then all zeroes in the starting so 0's are sorted. Then start another loop from "write" to the end and check if the number is 2 then swap it with the end pointer so now all the 2's are sorted. (Hence, the array is sorted)


# SORT COLORS (optimal) --> O(n) time and O(1) space --> DUTCH FLAG METHOD
def sortColors(arr: list[int]) -> None:
    n: int = len(arr)
    low: int = 0
    mid: int = 0
    high: int = n - 1

    while mid <= high:
        if arr[mid] == 0:
            arr[low], arr[mid] = arr[mid], arr[low]
            low += 1
            mid += 1
        elif arr[mid] == 1:
            mid += 1
        else:
            arr[mid], arr[high] = arr[high], arr[mid]
            high -= 1


# TRAPPING RAIN WATER
def trap(arr: list[int]) -> int:
    left: int = 0
    right: int = len(arr) - 1
    maxL: int = 0
    maxR: int = 0
    total: int = 0

    while left < right:
        if arr[left] < arr[right]:
            if arr[left] >= maxL:
                maxL = arr[left]
            else:
                total += maxL - arr[left]
            left += 1
        else:
            if arr[right] >= maxR:
                maxR = arr[right]
            else:
                total += maxR - arr[right]
            right -= 1


def main():
    # TWO SUM 1 (Array is not sorted)
    twoSum1arr: list[int] = [5, 4, 3, 12, 64, 23, 2]
    target1: int = 25
    twoSum1Index: list[int] = twoSum1Optimal(twoSum1arr, target1)
    print(twoSum1Index)

    # TWO SUM 2 (Array is sorted)
    twoSum2arr: list[int] = [1, 3, 4, 6, 8, 12, 34, 45]
    target2: int = 4
    twoSum2Index: list[int] = twoSum2Optimal(twoSum2arr, target2)
    print(twoSum2Index)

    # VALID PALINDROME
    palindromeStr: str = "My name is Ravi, my roll no. is 5"
    palindromeResult: bool = isValidPalindrome(palindromeStr)
    print(palindromeResult)

    # 3SUM
    threeSumArr: list[int] = [-1, 0, 1, 2, -1, -4]
    sum0Result: list[list[int]] = threeSum(threeSumArr)
    print(sum0Result)

    # CONTAINER WITH MOST WATER
    height: list[int] = [1, 8, 6, 2, 5, 4, 8, 3, 7]
    maxAreaResult: int = maxArea(height)
    print(maxAreaResult)

    # VALID TRIANGE NUMBER
    triange: list[int] = [2, 2, 3, 4]
    validTriangles: int = triangleNumber(triange)
    print(validTriangles)

    # MOVE ZEROES
    nonZeroArr: list[int] = [0, 1, 0, 3, 12]
    moveZeroes(nonZeroArr)
    print(nonZeroArr)

    # SORT COLORS
    colors: list[int] = [2, 0, 2, 1, 1, 0]
    sortColors(colors)
    print(colors)

    # TRAPPING RAIN WATER
    rainWater: list[int] = [0, 1, 0, 2, 1, 0, 1, 3, 2, 1, 2, 1]
    trapResult: int = trap(rainWater)
    print(trapResult)


main()
