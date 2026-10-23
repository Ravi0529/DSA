# SPIRAL MATRIX (optimal) --> O(n^2) time and O(1) space
def spiral_order(matrix):
    n = len(matrix)
    m = len(matrix[0])

    left, right = 0, m - 1
    top, bottom = 0, n - 1

    ans = []

    while top <= bottom and left <= right:
        for i in range(left, right + 1):
            ans.append(matrix[top][i])
        top += 1

        for i in range(top, bottom + 1):
            ans.append(matrix[i][right])
        right -= 1

        if top <= bottom:
            for i in range(right, left - 1, -1):
                ans.append(matrix[bottom][i])
            bottom -= 1

        if left <= right:
            for i in range(bottom, top - 1, -1):
                ans.append(matrix[i][left])
            left += 1

    return ans


# ROTATE IMAGE (optimal) --> O(n^2) time and O(1) space
def rotate_image(matrix):
    n = len(matrix)

    for i in range(n):
        for j in range(i + 1, n):
            matrix[i][j], matrix[j][i] = matrix[j][i], matrix[i][j]

    for i in range(n):
        matrix[i].reverse()


# OR
def rotate_image_alternate(matrix):
    n = len(matrix)

    for i in range(n):
        for j in range(n // 2):
            matrix[i][j], matrix[i][n - j - 1] = matrix[i][n - j - 1], matrix[i][j]

    for i in range(n):
        for j in range(i + 1, n):
            matrix[i][j], matrix[j][i] = matrix[j][i], matrix[i][j]


# SET MATRIX ZEROES (optimal) --> O(r.c) time and O(1) space
def set_matrix_zeroes(matrix):
    r = len(matrix)
    c = len(matrix[0])

    first_row_zero = False
    first_col_zero = False

    for i in range(r):
        if matrix[i][0] == 0:
            first_col_zero = True
            break

    for j in range(c):
        if matrix[0][j] == 0:
            first_row_zero = True
            break

    for i in range(1, r):
        for j in range(1, c):
            if matrix[i][j] == 0:
                matrix[i][0] = 0
                matrix[0][j] = 0

    for i in range(1, r):
        for j in range(1, c):
            if matrix[i][0] == 0 or matrix[0][j] == 0:
                matrix[i][j] = 0

    if first_row_zero:
        for j in range(c):
            matrix[0][j] = 0

    if first_col_zero:
        for i in range(r):
            matrix[i][0] = 0


def main():
    # SPIRAL MATRIX
    matrix = [[1, 2, 3], [4, 5, 6], [7, 8, 9]]
    print("Spiral Order:", spiral_order(matrix))

    # ROTATE IMAGE
    matrix = [[1, 2, 3], [4, 5, 6], [7, 8, 9]]
    rotate_image(matrix)
    print("Rotated Image:", matrix)

    # SET MATRIX ZEROES
    matrix = [[1, 2, 3], [4, 0, 6], [7, 8, 9]]
    set_matrix_zeroes(matrix)
    print("Matrix after setting zeroes:", matrix)


main()
