# VALID PARENTHESES (brute force) --> O(n^2) time and O(n) space
def isValid0(s: str) -> bool:
    length = -1

    while len(s) != length:
        length = len(s)
        s = s.replace("()", "")
        s = s.replace("{}", "")
        s = s.replace("[]", "")

    return len(s) == 0


# VALID PARENTHESES (optimal) --> O(n) time and O(n) space
def isValid(s: str) -> bool:
    stack = []
    matchingBrackets = {")": "(", "}": "{", "]": "["}

    for char in s:
        if char in matchingBrackets:
            topElement = stack.pop() if stack else "#"

            if matchingBrackets[char] != topElement:
                return False

        else:
            stack.append(char)

    return not stack


# DECODED STRING (optimal) --> O(output) time and O(output) or O(n) space
def decodeString(s: str) -> str:
    stack = []
    curr_str = ""
    curr_num = 0

    for ch in s:
        if ch.isdigit():
            curr_num = curr_num * 10 + int(ch)
        elif ch == "[":
            stack.append((curr_num, curr_str))
            curr_num = 0
            curr_str = ""
        elif ch == "]":
            prev_num, prev_str = stack.pop()
            curr_str = prev_str + (curr_str * prev_num)
        else:
            curr_str += ch

    return curr_str


# LONGEST VALID PARENTHESES (optimal) --> O(n) time and space
def longestValidParentheses(s: str) -> int:
    stack = [-1]
    best = 0

    for i in range(len(s)):
        if s[i] == "(":
            stack.append(i)
        else:
            stack.pop()

            if not stack:
                stack.append(i)
            else:
                best = max(best, i - stack[-1])

    return best


# DAILY TEMPERATURES (optimal) --> O(n) time and space
def dailyTemperatures(temp: list[int]) -> list[int]:
    n: int = len(temp)
    ans = [0] * n
    stack = []

    for i in range(n):
        while stack and temp[stack[-1]] < temp[i]:
            j = stack.pop()
            ans[j] = i - j

        stack.append(i)

    return ans


def main():
    # VALID PARENTHESE
    parentheses: str = "({[]})"
    isValidStr: bool = isValid(parentheses)
    print(isValidStr)

    # DECODED STRING
    str1: str = "3[a2[c]]"
    decodedStr: str = decodeString(str1)
    print(decodedStr)

    # Longest Valid Parentheses
    str2: str = ")()())"
    longestParentheses: int = longestValidParentheses(str2)
    print(longestParentheses)

    # DAILY TEMPERATURES
    temp: list[int] = [73, 74, 75, 71, 69, 72, 76, 73]
    tempResult: list[int] = dailyTemperatures(temp)
    print(tempResult)


main()
