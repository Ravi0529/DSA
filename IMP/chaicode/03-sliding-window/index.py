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


# MAXIMUM SUM OF DISTINCT SUBARRAYS WITH LENGTH K (brute force) --> O(n.k) time and O(k)
def maximumSubArraySum0(arr: list[int], k: int) -> int:
    maxSum: int = 0
    n: int = len(arr)

    for i in range(n - k + 1):
        window = set()
        currSum = 0
        isValid = True

        for j in range(i, i + k):
            if arr[j] in window:
                isValid = False
                break
            window.add(arr[j])
            currSum += arr[j]

        if isValid:
            maxSum = max(maxSum, currSum)

    return maxSum


# MAXIMUM SUM OF DISTINCT SUBARRAYS WITH LENGTH K (optimal) --> O(n) time and O(k)
def maximumSubArraySum(arr: list[int], k: int) -> int:
    maxSum: int = 0
    currSum: int = 0
    window = set()
    left: int = 0

    for right in range(len(arr)):
        while arr[right] in window or (right - left + 1) > k:
            currSum -= arr[left]
            window.remove(arr[left])
            left += 1

        currSum += arr[right]
        window.add(arr[right])

        if (right - left + 1) == k:
            maxSum = max(currSum, maxSum)

    return maxSum


# MAXIMUM POINTS YOU CAN OBTAIN FROM CARDS (optimal) --> O(n) time and O(1) space
def maxScore(arr: list[int], k: int) -> int:
    leftSum = sum(arr[:k])
    rightSum = 0
    maxSum = leftSum

    rightIndex = len(arr) - 1

    for i in range(k - 1, -1, -1):
        leftSum -= arr[i]
        rightSum += arr[rightIndex]
        rightIndex -= 1

        maxSum = max(maxSum, leftSum + rightSum)

    return maxSum


# LONGEST SUBSTRING WITHOUT REPEATING CHARACTERS (brute force (using set)) --> O(n) time and O(min(n, m)) space
def lengthOfLongestSubstring0(s: str) -> int:
    maxLen = 0

    for i in range(len(s)):
        seen = set()

        for j in range(i, len(s)):
            if s[j] in seen:
                break

            seen.add(s[j])
            maxLen = max(maxLen, j - i + 1)

    return maxLen


# LONGEST SUBSTRING WITHOUT REPEATING CHARACTERS (better) --> O(n) time and O(min(n, m)) space
def lengthOfLongestSubstring1(s: str) -> int:
    window = set()
    maxLen = 0
    left = 0

    for right in range(len(s)):
        while s[right] in window:
            window.remove(s[left])
            left += 1

        window.add(s[right])
        maxLen = max(maxLen, right - left + 1)

    return maxLen


# LONGEST SUBSTRING WITHOUT REPEATING CHARACTERS (optimal) --> O(n) time and O(charset) space
def lengthOfLongestSubstring(s: str) -> int:
    last = {}
    maxLen = 0
    l = 0

    for r in range(len(s)):
        char = s[r]
        if char in last and last[char] >= l:
            l = last[char] + 1

        last[char] = r
        maxLen = max(maxLen, r - l + 1)

    return maxLen


# LONGEST REPEATING CHARACTER REPLACEMENT (brute force) --> O(n^2) time and O(26) space
def characterReplacement0(s: str, k: int) -> int:
    n = len(s)
    ans = 0

    for i in range(n):
        freq = [0] * 26
        max_freq = 0

        for j in range(i, n):
            idx = ord(s[j]) - ord("A")
            freq[idx] += 1
            max_freq = max(max_freq, freq[idx])

            window = j - i + 1

            if window - max_freq <= k:
                ans = max(ans, window)

    return ans


# LONGEST REPEATING CHARACTER REPLACEMENT (optimal) --> O(n) time and O(26) space
def characterReplacement(s: str, k: int) -> int:
    freq = [0] * 26
    left, maxFreq, ans = 0

    for right in range(len(s)):
        idx = ord(s[right]) - ord("A")
        freq[idx] += 1

        maxFreq = max(maxFreq, freq[idx])

        while (right - left + 1) - maxFreq > k:
            freq[ord(s[right]) - ord("A")] -= 1
            left += 1

        ans = max(ans, right - left + 1)

    return ans


# MINIMUM WINDOW SUBSTRING (optimal) --> O(|s| + |t|) time and O(|t|) space
def minimumWindowSubstring(s: str, t: str) -> int:
    if not t or not s:
        return ""

    need = {}
    for char in t:
        need[char] = need.get(char, 0) + 1

    required = len(need)
    window = {}
    have = 0
    left = 0

    min_len = float("inf")
    best_indices = [-1, -1]

    for right in range(len(s)):
        char = s[right]
        window[char] = window.get(char, 0) + 1

        if char in need and window[char] == need[char]:
            have += 1

        while have == required:
            if (right - left + 1) < min_len:
                min_len = right - left + 1
                best_indices = [left, right]

            left_char = s[left]
            window[left_char] -= 1

            if left_char in need and window[left_char] < need[left_char]:
                have -= 1

            left += 1

    l, r = best_indices
    return s[l : r + 1] if min_len != float("inf") else ""


# PERMUTATION IN STRING (optimal) --> O(n) time and O(k) space
from collections import deque


def checkInclusion(s1: str, s2: str) -> bool:
    k = len(s1)
    n = len(s2)
    if k > n:
        return False

    target = [0] * 26
    window = [0] * 26

    for i in range(k):
        target[ord(s1[i]) - ord("a")] += 1
        window[ord(s2[i]) - ord("a")] += 1

    if target == window:
        return True

    for right in range(k, n):
        window[ord(s2[right]) - ord("a")] += 1
        window[ord(s2[right - k]) - ord("a")] -= 1

        if target == window:
            return True

    return False


# SLIDING WINDOW MAXIMUM (optimal) --> O(n) time and O(1) space
def maxSlidingWindow(nums: list[int], k: int) -> list[int]:
    ans = []
    dq = deque()

    for i in range(len(nums)):
        while dq and nums[dq[-1]] <= nums[i]:
            dq.pop()

        dq.append(i)

        if dq[0] <= i - k:
            dq.popleft()
        if i >= k - 1:
            ans.append(nums[dq[0]])

    return ans


def main():
    # MAXIMUM AVERAGE SUBARRAY I
    arrRange: list[int] = [1, 12, -5, -6, 50, 3]
    k1: int = 4
    maxAvg: float = findMaxAverage(arrRange, k1)
    print(maxAvg)

    # MAXIMUM SUM OF DISTINCT SUBARRAYS WITH LENGTH K
    arr1: list[int] = [1, 5, 4, 2, 9, 9, 9]
    k2: int = 3
    maxSubArr: int = maximumSubArraySum(arr1, k2)
    print(maxSubArr)

    # MAXIMUM POINTS YOU CAN OBTAIN FROM CARDS
    cardPoints: list[int] = [1, 2, 3, 4, 5, 6, 1]
    k3: int = 3
    finalScore: int = maxScore(cardPoints, k3)
    print(finalScore)

    # LONGEST SUBSTRING WITHOUT REPEATING CHARACTERS
    alphabets: str = "abcabcbb"
    longestSubStr: int = lengthOfLongestSubstring(alphabets)
    print(longestSubStr)

    # LONGEST REPEATING CHARACTER REPLACEMENT
    chars: str = "AABABABBAA"
    charReplacement: int = characterReplacement(chars, 1)
    print(charReplacement)

    # MINIMUM WINDOW SUBSTRING
    s: str = "BANCFETGAXCBWAC"
    t: str = "ABC"
    minWindow: str = minimumWindowSubstring(s, t)
    print(minWindow)

    # PERMUTATION IN STRING
    s1: str = "ab"
    s2: str = "eidbaooo"
    isPermutation: bool = checkInclusion(s1, s2)
    print(isPermutation)

    # SLIDING WINDOW MAXIMUM
    numsArr: list[int] = [1, 3, -1, 3, 5, 6, 7]
    k4: int = 3
    maxOutputs: list[int] = maxSlidingWindow(numsArr, k4)
    print(maxOutputs)


main()
