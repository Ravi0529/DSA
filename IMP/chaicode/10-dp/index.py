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


main()
