# Definition for a binary tree node
class TreeNode:
    def __init__(self, val=0, left=None, right=None):
        self.val = val
        self.left = left
        self.right = right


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


main()
