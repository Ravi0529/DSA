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


def main():
    # VALID PARENTHESE
    parentheses: str = "({[]})"
    isValidStr: bool = isValid(parentheses)
    print(isValidStr)


main()
