# Definition for a binary tree node
class TreeNode:
    def __init__(self, val=0, left=None, right=None):
        self.val = val
        self.left = left
        self.right = right


class Node:
    def __init__(self, val=0, neighbors=None):
        self.val = val
        self.neighbors = neighbors if neighbors is not None else []


# MAXIMUM DEPTH OF BINARY TREE (optimal) --> O(n) time and O(h) space
def maxDepth(root: TreeNode) -> int:
    if not root:
        return 0

    left: int = maxDepth(root.left)
    right: int = maxDepth(root.right)

    return 1 + max(left, right)


# PATH SUM (optimal) --> O(n) time and O(h) space
def hasPathSum(root: TreeNode, targetSum: int) -> bool:
    if not root:
        return False

    if not root.left and not root.right:
        return targetSum == root.val

    remainingSum: int = targetSum - root.val
    return hasPathSum(root.left, remainingSum) or hasPathSum(root.right, remainingSum)


# VALID BINARY SEARCH (optimal) --> O(n) time and O(h) space
def dfs(node: TreeNode, lower: float, upper: float) -> bool:
    if not node:
        return True

    if node.val <= lower or node.val >= upper:
        return False

    return dfs(node.left, lower, node.val) and dfs(node.right, node.val, upper)


def isValidBST(root: TreeNode) -> bool:
    return dfs(root, float("-inf"), float("inf"))


# BINARY TREE TILT (optimal) --> O(n) time and O(h) space
total: int = 0


def dfs1(node: TreeNode) -> int:
    if not node:
        return 0

    sumL: int = dfs1(node.left)
    sumR: int = dfs1(node.right)

    total += abs(sumL - sumR)

    return node.val + sumL + sumR


def findTilt(root: TreeNode) -> int:
    dfs1(root)
    return total


# DIAMETER OF A BINARY TREE (optimal) --> O(n) time ans O(h) space
best: int = 0


def height(node: TreeNode) -> int:
    if not node:
        return 0

    left: int = height(node.left)
    right: int = height(node.right)

    best = max(best, (left + 1) + (right + 1))

    return 1 + max(left, right)


def diameterOfABinaryTree(root: TreeNode) -> int:
    height(root)
    return best


# PATH SUM II (optimal) --> O(n) time and O(h) space
ans: list = []
path: list = []


def dfs2(node: TreeNode, remaining: int) -> None:
    if not node:
        return

    path.append(node.val)

    if not node.left and not node.right and remaining == 0:
        ans.append(list(path))

    dfs2(node.left, remaining)
    dfs2(node.right, remaining)

    path.pop()


def pathSum2(root: TreeNode, targetSum: int) -> list:
    dfs2(root, targetSum)
    return ans


# LONGEST UNIVALUE PATH (optimal) --> O(n) time and O(h) space
bestUni = 0


def arrow(node: TreeNode) -> int:
    if not node:
        return 0

    lRaw: int = arrow(node.left)
    rRaw: int = arrow(node.right)

    lArm: int = 0
    rArm: int = 0

    if node.left and node.left.val == node.val:
        lArm = lRaw + 1

    if node.right and node.right.val == node.val:
        rArm = rRaw + 1

    bestUni = max(bestUni, lArm + rArm)

    return max(lArm, rArm)


def longestUnivaluePath(root: TreeNode) -> int:
    arrow(root)
    return bestUni


# INVERT BINARY TREE (optimal) --> O(n) time and O(h) space
def invertBinaryTree(root: TreeNode) -> TreeNode:
    if not root:
        return None

    root.left, root.right = invertBinaryTree(root.right), invertBinaryTree(root.left)

    return root


# SAME TREE (optimal) --> O(n) time and O(h) space
def isSameTree(p: TreeNode, q: TreeNode) -> bool:
    if not p and not q:
        return True

    if not p or not q:
        return False

    if p.val != q.val:
        return False

    return isSameTree(p.left, q.left) and isSameTree(p.right, q.right)


# LOWEST COMMON ANCESTOR OF A BINARY TREE (optimal) --> O(n) time and O(h) space
def lowestCommonAncestor(root: TreeNode, p: TreeNode, q: TreeNode) -> TreeNode:
    if not root or root == p or root == q:
        return root

    left: TreeNode = lowestCommonAncestor(root.left, p, q)
    right: TreeNode = lowestCommonAncestor(root.right, p, q)

    if left and right:
        return root

    return left if left else right


# BINARY TREE MAXIMUM PATH SUM (optimal) --> O(n) time and O(h) space
maxSum: int = float("-inf")


def maxGain(node: TreeNode) -> int:
    if not node:
        return 0

    leftGain: int = max(maxGain(node.left), 0)
    rightGain: int = max(maxGain(node.right), 0)

    priceNewPath: int = node.val + leftGain + rightGain

    maxSum = max(maxSum, priceNewPath)

    return node.val + max(leftGain, rightGain)


def maxPathSum(root: TreeNode) -> int:
    maxGain(root)
    return maxSum


# SERIALIZE AND DESERIALIZE BINARY TREE (optimal) --> O(n) time and O(h) space
class Codec:
    def serialize(self, root: TreeNode) -> str:
        """Encodes a tree to a single string."""
        if not root:
            return "null"

        left_serialized: str = self.serialize(root.left)
        right_serialized: str = self.serialize(root.right)

        return f"{root.val},{left_serialized},{right_serialized}"

    def deserialize(self, data: str) -> TreeNode:
        """Decodes your encoded data to tree."""
        values: list = data.split(",")
        self.index: int = 0

        def buildTree() -> TreeNode:
            if self.index >= len(values) or values[self.index] == "null":
                self.index += 1
                return None

            node: TreeNode = TreeNode(int(values[self.index]))
            self.index += 1
            node.left = buildTree()
            node.right = buildTree()

            return node

        return buildTree()


# CLONE GRAPH (optimal) --> O(v + e) time and O(v) space
mp = {}


def cloneGraph(node: Node) -> Node:
    if not node:
        return None

    if node in mp:
        return mp[node]

    copy: Node = Node(node.val)
    mp[node] = copy

    for neighbor in node.neighbors:
        copy.neighbors.append(cloneGraph(neighbor))

    return copy


# FLOOD FILL (optimal) --> O(r.c) time and O(r.c) space
def dfsFloodFill(
    image: list, sr: int, sc: int, newColor: int, originalColor: int
) -> None:
    if (
        sr < 0
        or sr >= len(image)
        or sc < 0
        or sc >= len(image[0])
        or image[sr][sc] != originalColor
    ):
        return

    image[sr][sc] = newColor

    dfsFloodFill(image, sr + 1, sc, newColor, originalColor)
    dfsFloodFill(image, sr - 1, sc, newColor, originalColor)
    dfsFloodFill(image, sr, sc + 1, newColor, originalColor)
    dfsFloodFill(image, sr, sc - 1, newColor, originalColor)


def floodFill(image: list, sr: int, sc: int, newColor: int) -> list:
    if not image or sr < 0 or sr >= len(image) or sc < 0 or sc >= len(image[0]):
        return image

    originalColor = image[sr][sc]
    if originalColor == newColor:
        return image

    dfsFloodFill(image, sr, sc, newColor, originalColor)
    return image


# NUMBER OF ISLANDS (optimal) --> O(r.c) time and O(r.c) space
def dfsIslands(grid: list, r: int, c: int) -> None:
    if r < 0 or r >= len(grid) or c < 0 or c >= len(grid[0]) or grid[r][c] != "1":
        return

    grid[r][c] = "0"

    dfsIslands(grid, r + 1, c)
    dfsIslands(grid, r - 1, c)
    dfsIslands(grid, r, c + 1)
    dfsIslands(grid, r, c - 1)


def numIslands(grid: list) -> int:
    if not grid or not grid[0]:
        return 0

    count: int = 0

    for r in range(len(grid)):
        for c in range(len(grid[0])):
            if grid[r][c] == "1":
                count += 1
                dfsIslands(grid, r, c)

    return count


def main():
    # MAXIMUM DEPTH OF BINARY TREE
    root = TreeNode(3)
    root.left = TreeNode(9)
    root.right = TreeNode(20)
    root.right.left = TreeNode(15)
    root.right.right = TreeNode(7)

    print("Maximum Depth of Binary Tree:", maxDepth(root))  # Output: 3

    # PATH SUM
    root2 = TreeNode(5)
    root2.left = TreeNode(4)
    root2.right = TreeNode(8)
    root2.left.left = TreeNode(11)
    root2.right.left = TreeNode(13)
    root2.right.right = TreeNode(4)
    root2.left.left.left = TreeNode(7)
    root2.left.left.right = TreeNode(2)
    targetSum = 22

    print("Path Sum Exists:", hasPathSum(root2, targetSum))  # Output: True

    # VALID BINARY SEARCH
    root3 = TreeNode(2)
    root3.left = TreeNode(1)
    root3.right = TreeNode(3)
    print("Is Valid BST:", isValidBST(root3))  # Output: True

    # BINARY TREE TILT
    root4 = TreeNode(1)
    root4.left = TreeNode(2)
    root4.right = TreeNode(3)
    print("Total Tilt of the Binary Tree:", findTilt(root4))  # Output: 1

    # DIAMETER OF A BINARY TREE
    root5 = TreeNode(1)
    root5.left = TreeNode(2)
    root5.right = TreeNode(3)
    root5.left.left = TreeNode(4)
    root5.left.right = TreeNode(5)
    print("Diameter of the Binary Tree:", diameterOfABinaryTree(root5))  # Output: 4

    # PATH SUM II
    root6 = TreeNode(5)
    root6.left = TreeNode(4)
    root6.right = TreeNode(8)
    root6.left.left = TreeNode(11)
    root6.right.left = TreeNode(13)
    root6.right.right = TreeNode(4)
    root6.left.left.left = TreeNode(7)
    root6.left.left.right = TreeNode(2)
    targetSum2 = 22
    print(
        "All Paths with Sum:", pathSum2(root6, targetSum2)
    )  # Output: [[5, 4, 11, 2], [5, 8, 4, 5]]

    # LONGEST UNIVALUE PATH
    root7 = TreeNode(5)
    root7.left = TreeNode(4)
    root7.right = TreeNode(5)
    root7.left.left = TreeNode(1)
    root7.left.right = TreeNode(1)
    root7.right.right = TreeNode(5)

    print("Longest Univalue Path:", longestUnivaluePath(root7))  # Output: 2

    # INVERT BINARY TREE
    root8 = TreeNode(4)
    root8.left = TreeNode(2)
    root8.right = TreeNode(7)
    root8.left.left = TreeNode(1)
    root8.left.right = TreeNode(3)
    root8.right.left = TreeNode(6)
    root8.right.right = TreeNode(9)

    invertedRoot = invertBinaryTree(root8)
    print("Inverted Binary Tree Root:", invertedRoot.val)  # Output: 4

    # SAME TREE
    root9 = TreeNode(1)
    root9.left = TreeNode(2)
    root9.right = TreeNode(3)
    root10 = TreeNode(1)
    root10.left = TreeNode(2)
    root10.right = TreeNode(3)

    print("Are Trees Same:", isSameTree(root9, root10))  # Output: True

    # LOWEST COMMON ANCESTOR OF A BINARY TREE
    root11 = TreeNode(3)
    root11.left = TreeNode(5)
    root11.right = TreeNode(1)
    root11.left.left = TreeNode(6)
    root11.left.right = TreeNode(2)
    root11.right.left = TreeNode(0)
    root11.right.right = TreeNode(8)

    p = root11.left  # Node with value 5
    q = root11.right  # Node with value 1

    lca = lowestCommonAncestor(root11, p, q)
    print("Lowest Common Ancestor:", lca.val)  # Output: 3

    # BINARY TREE MAXIMUM PATH SUM
    root12 = TreeNode(-10)
    root12.left = TreeNode(9)
    root12.right = TreeNode(20)
    root12.right.left = TreeNode(15)
    root12.right.right = TreeNode(7)

    print("Maximum Path Sum:", maxPathSum(root12))  # Output: 42

    # SERIALIZE AND DESERIALIZE BINARY TREE
    codec = Codec()
    serialized = codec.serialize(root12)
    print(
        "Serialized Tree:", serialized
    )  # Output: "-10,9,null,null,20,15,null,null,7,null,null"
    deserialized = codec.deserialize(serialized)
    print("Deserialized Tree Root:", deserialized.val)  # Output: -10

    # CLONE GRAPH
    node1 = Node(1)
    node2 = Node(2)
    node3 = Node(3)
    node1.neighbors = [node2, node3]

    copiedGraph = cloneGraph(node1)
    print("Copied Graph Node Value:", copiedGraph.val)  # Output: 1

    # FLOOD FILL
    image = [[1, 1, 1], [1, 1, 0], [1, 0, 1]]
    sr, sc, newColor = 1, 1, 2
    filledImage = floodFill(image, sr, sc, newColor)
    print(
        "Flood Filled Image:", filledImage
    )  # Output: [[2, 2, 2], [2, 2, 0], [2, 0, 1]]

    # NUMBER OF ISLANDS
    grid = [
        ["1", "1", "0", "0", "0"],
        ["1", "1", "0", "0", "0"],
        ["0", "0", "1", "0", "0"],
        ["0", "0", "0", "1", "1"],
    ]
    print("Number of Islands:", numIslands(grid))  # Output: 3


main()
