# PASCAL TRIANGLE (optimal) --> O(n^2) time and space
def generate_row(row):
    ans = 1
    ans_row = [ans]

    for col in range(1, row):
        ans = ans * (row - col)
        ans = ans // col  # This calculates --> next = curr * (row - col) // col
        ans_row.append(ans)

    return ans_row


def generate(num_rows):
    ans = []

    for i in range(1, num_rows + 1):
        ans.append(generate_row(i))

    return ans


# CLIMBING STAIRS (optimal) --> O(n) time and space
def climbing_stairs(n):
    dp = [0] * (n + 1)

    dp[0] = 1
    dp[1] = 1

    for i in range(2, n + 1):
        dp[i] = dp[i - 1] + dp[i - 2]

    return dp[n]


# COMBINATION SUM 4 (DICE COMBINATION --> optimal) --> O(n * k) time and O(n) space
def combination_sum4(nums, target):
    dp = [0] * (target + 1)
    dp[0] = 1

    for i in range(1, target + 1):
        for num in nums:
            if i - num >= 0:
                dp[i] += dp[i - num]

    return dp[target]


# MAXIMUM SUBARRAY (optimal) --> O(n) time and O(1) space
def max_subarray(nums):
    max_sum = nums[0]
    current_sum = nums[0]

    for i in range(1, len(nums)):
        current_sum = max(nums[i], current_sum + nums[i])
        max_sum = max(max_sum, current_sum)

    return max_sum


# HOUSE ROBBER (optimal) --> O(n) time and O(n) space
def rob(nums):
    if not nums:
        return 0
    if len(nums) == 1:
        return nums[0]

    dp = [0] * len(nums)
    dp[0] = nums[0]
    dp[1] = max(nums[0], nums[1])

    for i in range(2, len(nums)):
        dp[i] = max(dp[i - 1], dp[i - 2] + nums[i])

    return dp[-1]


# COIN CHANGE (optimal) --> O(n * amount) time and O(amount) space
def coinChange(coins, amount):
    dp = [float("inf")] * (amount + 1)
    dp[0] = 0

    for i in range(1, amount + 1):
        for coin in coins:
            if i - coin >= 0:
                dp[i] = min(dp[i], dp[i - coin] + 1)

    return dp[amount] if dp[amount] != float("inf") else -1


# LONGEST COMMON SUBSEQUENCE (optimal) --> O(m * n) time and O(m * n) space
def longestCommonSubsequence(text1, text2):
    m, n = len(text1), len(text2)
    dp = [[0] * (n + 1) for _ in range(m + 1)]

    for i in range(1, m + 1):
        for j in range(1, n + 1):
            if text1[i - 1] == text2[j - 1]:
                dp[i][j] = dp[i - 1][j - 1] + 1
            else:
                dp[i][j] = max(dp[i - 1][j], dp[i][j - 1])

    return dp[m][n]


# EDIT DISTANCE (optimal) --> O(n^2) time and space
def minDistance(word1, word2):
    m, n = len(word1), len(word2)
    dp = [[0] * (n + 1) for _ in range(m + 1)]

    for i in range(m + 1):
        dp[i][0] = i
    for j in range(n + 1):
        dp[0][j] = j

    for i in range(1, m + 1):
        for j in range(1, n + 1):
            if word1[i - 1] == word2[j - 1]:
                dp[i][j] = dp[i - 1][j - 1]
            else:
                dp[i][j] = min(dp[i - 1][j], dp[i][j - 1], dp[i - 1][j - 1]) + 1

    return dp[m][n]


# COUNTING BITS (optimal) --> O(n) time and space
def countBits(n):
    dp = [0] * (n + 1)

    for i in range(1, n + 1):
        dp[i] = dp[i >> 1] + (i & 1)

    return dp


# DECODE WAYS (optimal) --> O(n) time and space
def numDecodings(s):
    if not s or s[0] == "0":
        return 0

    n = len(s)
    dp = [0] * (n + 1)
    dp[0] = 1
    dp[1] = 1

    for i in range(2, n + 1):
        if s[i - 1] != "0":
            dp[i] += dp[i - 1]
        if "10" <= s[i - 2 : i] <= "26":
            dp[i] += dp[i - 2]

    return dp[n]


# UNIQUE PATHS (optimal) --> O(m * n) time and space
def uniquePaths(m, n):
    if m == 0 or n == 0:
        return 0

    dp = [[1] * n for _ in range(m)]

    for i in range(1, m):
        dp[i][0] = 1

    for j in range(1, n):
        dp[0][j] = 1

    for i in range(1, m):
        for j in range(1, n):
            dp[i][j] = dp[i - 1][j] + dp[i][j - 1]

    return dp[m - 1][n - 1]


# MAXIMUM SQUARES (optimal) --> O(m * n) time and space
def maximalSquare(matrix):
    if not matrix or not matrix[0]:
        return 0

    m, n = len(matrix), len(matrix[0])
    dp = [[0] * n for _ in range(m)]
    max_side = 0

    for i in range(m):
        for j in range(n):
            if matrix[i][j] == "1":
                if i == 0 or j == 0:
                    dp[i][j] = 1
                else:
                    dp[i][j] = min(dp[i - 1][j], dp[i][j - 1], dp[i - 1][j - 1]) + 1
                max_side = max(max_side, dp[i][j])

    return max_side * max_side


# LONGEST INCREASING SUBSEQUENCE (optimal) --> O(n^2) time and O(n) space
def lengthOfLIS(nums):
    if not nums:
        return 0

    n = len(nums)
    dp = [1] * n

    for i in range(1, n):
        for j in range(i):
            if nums[i] > nums[j]:
                dp[i] = max(dp[i], dp[j] + 1)

    return max(dp)


# WORD BREAK (optimal) --> O(n^3) time and O(n) space
def wordBreak(s, wordDict):
    word_set = set(wordDict)
    n = len(s)
    dp = [False] * (n + 1)
    dp[0] = True

    for i in range(1, n + 1):
        for j in range(i):
            if dp[j] and s[j:i] in word_set:
                dp[i] = True
                break

    return dp[n]


# MAXIMUM PROFIT IN JOB SCHEDULING (optimal) --> O(n log n) time and O(n) space
def jobScheduling(startTime, endTime, profit):
    jobs = sorted(zip(startTime, endTime, profit), key=lambda x: x[1])
    n = len(jobs)
    dp = [0] * (n + 1)

    def binary_search(index):
        low, high = 0, index - 1
        while low <= high:
            mid = (low + high) // 2
            if jobs[mid][1] <= jobs[index][0]:
                if jobs[mid + 1][1] <= jobs[index][0]:
                    low = mid + 1
                else:
                    return mid
            else:
                high = mid - 1
        return -1

    for i in range(1, n + 1):
        include_profit = jobs[i - 1][2]
        l = binary_search(i - 1)
        if l != -1:
            include_profit += dp[l + 1]
        dp[i] = max(dp[i - 1], include_profit)

    return dp[n]


# PAINT HOUSE (optimal) --> O(n) time and space
def paintHouse(costs):
    if not costs:
        return 0

    n = len(costs)
    dp = [[0] * 3 for _ in range(n)]

    dp[0] = costs[0]

    for i in range(1, n):
        dp[i][0] = costs[i][0] + min(dp[i - 1][1], dp[i - 1][2])
        dp[i][1] = costs[i][1] + min(dp[i - 1][0], dp[i - 1][2])
        dp[i][2] = costs[i][2] + min(dp[i - 1][0], dp[i - 1][1])

    return min(dp[n - 1])


def main():
    # PASCAL TRIANGLE
    num_rows = 5
    pascal_triangle = generate(num_rows)
    print(f"Pascal's Triangle with {num_rows} rows:")
    for row in pascal_triangle:
        print(" ".join(map(str, row)))

    # CLIMBING STAIRS
    n = 5
    ways = climbing_stairs(n)
    print(f"Number of ways to climb {n} stairs: {ways}")

    # COMBINATION SUM 4
    nums = [1, 2, 3]
    target = 4
    combinations = combination_sum4(nums, target)
    print(
        f"Number of combinations to reach target {target} using {nums}: {combinations}"
    )

    # MAXIMUM SUBARRAY
    nums = [-2, 1, -3, 4, -1, 2, 1, -5, 4]
    max_sum = max_subarray(nums)
    print(f"Maximum subarray sum: {max_sum}")

    # HOUSE ROBBER
    houses = [2, 7, 9, 3, 1]
    max_robbed_amount = rob(houses)
    print(f"Maximum amount that can be robbed: {max_robbed_amount}")

    # COIN CHANGE
    coins = [1, 2, 5]
    amount = 11
    min_coins = coinChange(coins, amount)
    print(f"Minimum number of coins to make amount {amount}: {min_coins}")

    # LONGEST COMMON SUBSEQUENCE
    text1 = "abcde"
    text2 = "ace"
    lcs_length = longestCommonSubsequence(text1, text2)
    print(
        f'Length of longest common subsequence between "{text1}" and "{text2}": {lcs_length}'
    )

    # EDIT DISTANCE
    word1 = "horse"
    word2 = "ros"
    edit_distance = minDistance(word1, word2)
    print(f'Minimum edit distance between "{word1}" and "{word2}": {edit_distance}')

    # COUNTING BITS
    n = 5
    bits_count = countBits(n)
    print(f"Counting bits from 0 to {n}: {bits_count}")

    # DECODE WAYS
    decode_string = "226"
    decode_ways = numDecodings(decode_string)
    print(f'Number of ways to decode "{decode_string}": {decode_ways}')

    # UNIQUE PATHS
    m = 3
    n = 7
    unique_paths_count = uniquePaths(m, n)
    print(f"Number of unique paths in a {m}x{n} grid: {unique_paths_count}")

    # MAXIMUM SQUARES
    matrix = [
        ["1", "0", "1", "0", "0"],
        ["1", "0", "1", "1", "1"],
        ["1", "1", "1", "1", "1"],
        ["1", "0", "0", "1", "0"],
    ]
    max_square_area = maximalSquare(matrix)
    print(f"Area of the largest square containing only 1's: {max_square_area}")

    # LONGEST INCREASING SUBSEQUENCE
    nums = [10, 9, 2, 5, 3, 7, 101, 18]
    lis_length = lengthOfLIS(nums)
    print(f"Length of longest increasing subsequence: {lis_length}")

    # WORD BREAK
    word_break_str = "leetcode"
    word_dict = ["leet", "code"]
    can_break = wordBreak(word_break_str, word_dict)
    print(
        f'Can the string "{word_break_str}" be segmented into words from the dictionary? {"Yes" if can_break else "No"}'
    )

    # MAXIMUM PROFIT IN JOB SCHEDULING
    start_time = [1, 2, 3, 3]
    end_time = [3, 4, 5, 6]
    profit = [50, 10, 40, 70]
    max_profit = jobScheduling(start_time, end_time, profit)
    print(f"Maximum profit from job scheduling: {max_profit}")

    # PAINT HOUSE
    paint_costs = [[17, 2, 17], [16, 16, 5], [14, 3, 19]]
    min_paint_cost = paintHouse(paint_costs)
    print(f"Minimum cost to paint all houses: {min_paint_cost}")


main()
