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


# GROUP ANAGRAMS (brute force) --> O(n.k log n) time and O(n.k) space
from collections import defaultdict


def groupAnagrams0(arr: list[str]) -> list[list[str]]:
    anagram_map = defaultdict(list)

    for s in arr:
        key = tuple(sorted(s))
        anagram_map[key].append(s)

    return list(anagram_map.values())


# GROUP ANAGRAMS (optimal) --> O(n.k) time and O(n.k) space
def groupAnagrams(arr: list[str]) -> list[list[str]]:
    anagram_map = defaultdict(list)

    for s in arr:
        count = [0] * 26
        for char in s:
            count[ord(char) - ord("a")] += 1

        anagram_map[tuple(count)].append(s)

    return list(anagram_map.values())


# TOP FREQUENCY (brute force) --> O(n log n) time and O(n) space
def topKFrequency0(nums: list[int], k: int) -> list[int]:
    count = {}
    for num in nums:
        count[num] = count.get(num, 0) + 1

    sorted_nums = sorted(count.keys(), key=lambda x: count[x], reverse=True)

    return sorted_nums[:k]


# TOP FREQUENCY (optimal) --> O(n) time and O(n) space
def topKFrequency(nums: list[int], k: int) -> list[int]:
    count = {}
    for num in nums:
        count[num] = count.get(num, 0) + 1

    buckets = [[] for _ in range(len(nums) + 1)]
    for num, freq in count.items():
        buckets[freq].append(num)

    result = []
    for i in range(len(buckets) - 1, 0, -1):
        for num in buckets[i]:
            result.append(num)
            if len(result) == k:
                return result

    return result


# PRODUCT OF ARRAY EXCEPT SELF (brute force) --> O(n^2) time and O(1) space
def productExceptSelf0(arr: list[int]) -> list[int]:
    n: int = len(arr)
    ans: list[int] = [1] * n

    for i in range(n):
        for j in range(n):
            if i != j:
                ans[i] *= arr[j]

    return ans


# PRODUCT OF ARRAY EXCEPT SELF (optimal) --> O(n) time and O(1) space
def productExceptSelf(arr: list[int]) -> list[int]:
    n: int = len(arr)
    ans: list[int] = [1] * n

    prefix: int = 1
    for i in range(n):
        ans[i] = prefix
        prefix *= arr[i]

    suffix: int = 1
    for i in range(n - 1, -1, -1):
        ans[i] *= suffix
        suffix *= arr[i]

    return ans


# LONGEST CONSECUTIVE SEQUENCE (brute force) --> O(n log n) time and O(n) space
def longestConsecutive0(arr: list[int]) -> int:
    sorted(arr)

    streak: int = 1
    best: int = 1
    for i in range(1, len(arr)):
        if arr[i] == arr[i - 1] + 1:
            streak += 1
        else:
            streak = 1
        best = max(streak, best)

    return best


# LONGEST CONSECUTIVE SEQUENCE (optimal) --> O(n) time and O(n) space
def longestConsecutive(arr: list[int]) -> int:
    numSet = set(arr)
    best: int = 0

    for n in numSet:
        if (n - 1) not in numSet:
            length = 1

            while (n + length) in numSet:
                length += 1

            best = max(length, best)

    return best


# ENCODE AND DECODE STRINGS (optimal) --> O(n) time and O(1) space
def encode(strs: list[str]) -> str:
    encodedString = ""
    for w in strs:
        encodedString += f"{len(w)}#{w}"
    return encodedString


def decode(s: str) -> list[str]:
    result = []
    ptr = 0

    while ptr < len(s):
        j = s.find("#", ptr)
        length = int(s[ptr:j])
        word = s[j + 1 : j + 1 + length]
        result.append(word)
        ptr = j + 1 + length

    return result


# MAXIMUM AVERAGE SUBARRAY I (brute force) --> O(n.k) time and O(1) space
def findMaxAverage0(arr: list[int], k: int) -> float:
    maxAvg = float("-inf")
    n: int = len(arr)

    for i in range(n - k + 1):
        sum = 0
        for j in range(i, i + k):
            sum += arr[j]

        currSum: float = sum / k
        maxAvg = max(maxAvg, currSum)

    return maxAvg


# MAXIMUM AVERAGE SUBARRAY I (optimal) --> O(n) time and O(1) space
def findMaxAverage(arr: list[int], k: int) -> float:
    currSum: float = 0
    for i in range(k):
        currSum += arr[i]

    maxSum: float = currSum
    for i in range(k, len(arr)):
        currSum += arr[i] - arr[i - k]
        maxSum = max(currSum, maxSum)

    return maxSum / k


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

    # GROUP ANAGRAMS
    groupAnagramsArr: list[str] = ["eat", "tea", "tan", "ate", "nat", "bat"]
    groupedAnagrams: list[list[str]] = groupAnagrams(groupAnagramsArr)
    for group in groupedAnagrams:
        print(group)

    # TOP K FREQUENCY
    frequencies: list[int] = [1, 1, 1, 2, 2, 3]
    k: int = 2
    topFrequencies: list[int] = topKFrequency(frequencies, k)
    print(topFrequencies)

    # PRODUCT OF ARRAY EXCEPT SELF
    numsArr: list[int] = [1, 2, 3, 4]
    productArr: list[int] = productExceptSelf(numsArr)
    print(productArr)

    # LONGEST CONSECUTIVE SEQUENCE
    seqArr: list[int] = [100, 4, 200, 1, 2, 3]
    longestSeq: int = longestConsecutive(seqArr)
    print(longestSeq)

    # ENCODE AND DECODE STRINGS
    encodeDecodeArr: list[str] = ["Hello", "World", "This", "Is", "A", "Test"]
    encodedString: str = encode(encodeDecodeArr)
    print(f"Encoded String: {encodedString}")
    decodedStrings: list[str] = decode(encodedString)
    print("Decoded Strings: ", end="")
    for s in decodedStrings:
        print(s, end=" ")

    # MAXIMUM AVERAGE SUBARRAY I
    arrRange: list[int] = [1, 12, -5, -6, 50, 3]
    k: int = 4
    maxAvg: float = findMaxAverage(arrRange, k)
    print(maxAvg)


main()
