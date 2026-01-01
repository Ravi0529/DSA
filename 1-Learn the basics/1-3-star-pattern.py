# 1
def main():
    n = int(input("Enter a number: "))
    for i in range(n):
        for j in range(n):
            print("*", end="")
        print()


# 2
def main():
    n = int(input("Enter a number: "))
    for i in range(n):
        for j in range(i + 1):
            print("*", end="")
        print()


# 3
def main():
    n = 5
    for i in range(n):
        for j in range(i + 1):
            print(j + 1, end="")
        print()


# 4
def main():
    n = 5
    for i in range(n):
        for j in range(i + 1):
            print(i + 1, end="")
        print()


# 5
def main():
    n = 5
    for i in range(n):
        for j in range(n - i):
            print("*", end="")
        print()


# 6
def main():
    n = 5
    for i in range(n):
        for j in range(n - i):
            print(j + 1, end="")
        print()


# 7
def main():
    n = 5
    for i in range(n):
        for j in range(n - i - 1):
            print(" ", end="")
        for k in range(2 * i + 1):
            print("*", end="")
        print()


# 8
def main():
    n = 5
    for i in range(n):
        for j in range(i):
            print(" ", end="")
        for k in range((2 * n) - (2 * i) - 1):
            print("*", end="")
        print()


# 9
def main():
    n = 5
    for i in range(n):
        for j in range(n - i - 1):
            print(" ", end="")
        for k in range(2 * i + 1):
            print("*", end="")
        print()
    for i in range(n):
        for j in range(i):
            print(" ", end="")
        for k in range((2 * n) - (2 * i) - 1):
            print("*", end="")
        print()


# 10
def main():
    n = 5
    for i in range(n):
        for j in range(i + 1):
            print("*", end="")
        print()
    for i in range(n):
        for j in range(n - i - 1):
            print("*", end="")
        print()


# 11
def main():
    n = 5
    for i in range(n):
        for j in range(i + 1):
            if (i + j) % 2 == 0:
                print(1, end="")
            else:
                print(0, end="")
        print()


# 12
def main():
    n = 5
    for i in range(n):
        for j in range(i + 1):
            print(j + 1, end="")
        for k in range((2 * n) - (2 * i) - 2):
            print(" ", end="")
        for l in range(i + 1, 0, -1):
            print(l + 1, end="")
        print()


# 13
def main():
    n = 5
    count = 1
    for i in range(n):
        for j in range(i + 1):
            print(count, end=" ")
            count += 1
        print()


# 14
def main():
    n = 5
    for i in range(n):
        for j in range(i + 1):
            print(chr(65 + j), end="")
        print()


# 15
def main():
    n = 5
    for i in range(n):
        for j in range(n - i):
            print(chr(65 + j), end="")
        print()


# 16
def main():
    n = 5
    for i in range(n):
        for j in range(i + 1):
            print(chr(65 + i), end="")
        print()


# 17
def main():
    n = 5
    for i in range(n):
        for j in range(n - i - 1):
            print(" ", end="")
        for k in range(i + 1):
            print(chr(65 + k), end="")
        for l in range(i, 0, -1):
            print(chr(64 + l), end="")
        print()


# 18
def main():
    n = 5
    for i in range(n):
        start_char = 69 - i
        for j in range(start_char, 70):
            print(chr(j), end="")
        print()


# 19
def main():
    n = 5
    for i in range(n):
        for j in range(n - i):
            print("*", end="")
        for k in range(2 * i):
            print(" ", end="")
        for l in range(n - i):
            print("*", end="")
        print()
    for i in range(n):
        for j in range(i + 1):
            print("*", end="")
        for k in range((2 * n) - (2 * i) - 2):
            print(" ", end="")
        for l in range(i + 1):
            print("*", end="")
        print()


# 20
def main():
    n = 5
    for i in range(n):
        for j in range(i + 1):
            print("*", end="")
        for k in range((2 * n) - (2 * i) - 2):
            print(" ", end="")
        for l in range(i + 1):
            print("*", end="")
        print()
    for i in range(n):
        for j in range(n - i):
            print("*", end="")
        for k in range(2 * i):
            print(" ", end="")
        for l in range(n - i):
            print("*", end="")
        print()


# 21
def main():
    n = 5
    for i in range(n):
        for j in range(n):
            if i == 0 or i == n - 1 or j == 0 or j == n - 1:
                print("*", end="")
            else:
                print(" ", end="")
        print()


# 22
def main():
    n = 5
    for i in range(2 * n - 1):
        for j in range(2 * n - 1):
            top = i
            left = j
            right = (2 * n - 2) - j
            bottom = (2 * n - 2) - i
            print(n - (min(min(top, bottom), min(left, right))), end=" ")
        print()


main()
