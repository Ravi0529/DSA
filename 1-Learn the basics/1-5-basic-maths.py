# 1.1
def count_digit(n):
    count = 0
    while n > 0:
        count += 1
        n //= 10
    print(count)


# 1.2
import math


def count_digit(n):
    print(int(math.log10(n)) + 1)


# 2
def reverse_num(n):
    rev = 0
    while n > 0:
        num = n % 10
        rev = rev * 10 + num
        n //= 10
    print(rev)


# 3
def check_palindrome(n):
    N = n
    rev = 0
    while n > 0:
        num = n % 10
        rev = rev * 10 + num
        n //= 10
    if N == rev:
        print("palindrome")
    else:
        print("not a palindrome")


# 4
def armstrong(n):
    N = n
    armstrong = 0
    count = int(math.log10(n)) + 1

    while n > 0:
        num = n % 10
        armstrong = armstrong + num**count
        n //= 10
    if armstrong == N:
        print("armstrong")
    else:
        print("not an armstrong")


# 5.1
def all_divisors(n):
    for i in range(1, n + 1):
        if n % i == 0:
            print(i)


# 5.2
def all_divisors(n):
    for i in range(1, int(n**0.5) + 1):
        if n % i == 0:
            print(i)
        if n % i == 0 and n / i != i:
            print(int(n / i))


# 6
def isPrime(n):
    for i in range(2, int(n**0.5) + 1):
        if n % i == 0:
            print("not a prime")
        else:
            print("prime")


# 7
def hcf(n1, n2):
    while n1 > 0 and n2 > 0:
        if n1 > n2:
            n1 = n1 % n2
        else:
            n2 = n2 % n1

    if n1 == 0:
        print(n2)
    else:
        print(n1)


count_digit(1455)
reverse_num(1234)
check_palindrome(1221)
armstrong(153)
all_divisors(12)
isPrime(7)
hcf(12, 16)
