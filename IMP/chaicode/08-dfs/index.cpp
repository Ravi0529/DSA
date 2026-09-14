#include <iostream>
#include <vector>
#include <unordered_map>
#include <set>
#include <algorithm>
#include <unordered_set>
#include <string>
#include <deque>
#include <climits>
#include <stack>
#include <queue>
#include <numeric>

using namespace std;

// Definition for a binary tree node
struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};

// MAXIMUM DEPTH OF BINARY TREE (optimal) --> O(n) time and O(h) space
int maxDepth(TreeNode* root) {
    if (root == nullptr) {
        return 0;
    }

    int left = maxDepth(root->left);
    int right = maxDepth(root->right);

    return 1 + max(left, right);
}

// PATH SUM (optimal) --> O(n) time and O(h) space
bool hasPathSum(TreeNode* root, int targetSum) {
    if (root == nullptr) {
        return false;
    }

    if (root->left == nullptr && root->right == nullptr) {
        return targetSum == root->val;
    }

    int remainingSum = targetSum - root->val;
    return hasPathSum(root->left, remainingSum) || hasPathSum(root->right, remainingSum);
}

int main() {
    // MAXIMUM DEPTH OF BINARY TREE
    TreeNode* root = new TreeNode(3);
    root->left = new TreeNode(9);
    root->right = new TreeNode(20);
    root->right->left = new TreeNode(15);
    root->right->right = new TreeNode(7);

    cout << "Maximum depth of the binary tree is: " << maxDepth(root) << endl;

    delete root->right->right;
    delete root->right->left;
    delete root->right;
    delete root->left;
    delete root;

    // PATH SUM
    TreeNode* root2 = new TreeNode(5);
    root2->left = new TreeNode(4);
    root2->right = new TreeNode(8);
    root2->left->left = new TreeNode(11);
    root2->right->left = new TreeNode(13);
    root2->right->right = new TreeNode(4);

    root2->left->left->left = new TreeNode(7);
    root2->left->left->right = new TreeNode(2);

    root2->right->right->right = new TreeNode(1);

    cout << "Has path with sum 22: " << (hasPathSum(root2, 22) ? "Yes" : "No") << endl;

    delete root2->right->right->right;
    delete root2->left->left->right;
    delete root2->left->left->left;
    delete root2->right->right;
    delete root2->right->left;
    delete root2->left->left;
    delete root2->right;
    delete root2->left;
    delete root2;
}
