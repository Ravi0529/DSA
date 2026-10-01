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

class Node {
public:
    int val;
    vector<Node*> neighbors;

    Node() {
        val = 0;
        neighbors = vector<Node*> ();
    }

    Node(int _val) {
        int val = _val;
        neighbors = vector<Node*> ();
    }

    Node(int _val, vector<Node*> _neighbors) {
        int val = _val;
        neighbors = _neighbors;
    }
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

// VALID BINARY SEARCH (optimal) --> O(n) time and O(h) space
bool dfs(TreeNode* node, long long low, long long high) {
    if (node == nullptr) return true;

    if (node->val <= low || node->val >= high) return false;

    return dfs(node->left, low, node->val) && dfs(node->right, node->val, high);
}

bool isValidBST(TreeNode* root) {
    return dfs(root, LLONG_MIN, LLONG_MAX);
}

// BINARY TREE TILT (optimal) --> O(n) time and O(h) space
int total = 0;

int dfs1(TreeNode* node) {
    if (node == nullptr) return 0;

    int sumL = dfs1(node->left);
    int sumR = dfs1(node->right);

    total += abs(sumL - sumR);

    return node->val + sumL + sumR;
}

int findTilt(TreeNode* root) {
    dfs1(root);
    return total;
}

// DIAMETER OF A BINARY TREE (optimal) --> O(n) time and O(h) space
int best = 0;

int height(TreeNode* node) {
    if (node == nullptr) {
        return -1;
    }

    int left = height(node->left);
    int right = height(node->right);

    best = max(best, (left + 1) + (right + 1));
    return 1 + max(left, right);
}

int diameterOfABinaryTree(TreeNode* root) {
    height(root);
    return best;
}

// PATH SUM II (optimal) --> O(n) time and O(h) space
vector<vector<int>> ans;
vector<int> path;

void dfs2(TreeNode* node, int remaining) {
    if (node == nullptr) {
        return;
    }

    path.push_back(node->val);

    if (node->left == nullptr && node->right == nullptr && remaining == 0) {
        ans.push_back(path);
    }

    dfs2(node->left, remaining);
    dfs2(node->right, remaining);

    path.pop_back();
}

vector<vector<int>> pathSum2(TreeNode* root, int TargetSum) {
    dfs2(root, TargetSum);
    return ans;
}

// LONGEST UNIVALUE PATH (optimal) --> O(n) time and O(h) space
int bestUni = 0;

int arrow(TreeNode* node) {
    if (node == nullptr) {
        return 0;
    }

    int lRaw = arrow(node->left);
    int rRaw = arrow(node->right);

    int lArm = 0;
    int rArm = 0;

    if (node->left != nullptr && node->left->val == node->val) {
        lArm = lRaw + 1;
    }

    if (node->right != nullptr && node->right->val == node->val) {
        rArm = rRaw + 1;
    }

    bestUni = max(bestUni, lArm + rArm);

    return max(lArm, rArm);
}

int longestUnivaluePath(TreeNode* root) {
    arrow(root);
    return bestUni;
}

// INVERT BINARY TREE (optimal) --> O(n) time and O(h) space
TreeNode* invertBinaryTree(TreeNode* root) {
    if (root == nullptr) {
        return nullptr;
    }

    swap(root->left, root->right);

    invertBinaryTree(root->left);
    invertBinaryTree(root->right);

    return root;
}

// SAME TREE (optimal) --> O(n) time and O(h) space
bool isSameTree(TreeNode* p, TreeNode* q) {
    if (p == nullptr && q == nullptr) {
        return true;
    }

    if (p == nullptr || q == nullptr) {
        return false;
    }

    if (p->val != q->val) {
        return false;
    }

    return isSameTree(p->left, q->left) && isSameTree(p->right, q->right);
}

// LOWEST COMMON ANCESTOR OF A BINARY TREE (optimal) --> O(n) time and O(h) space
TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
    if (root == nullptr || root == p || root == q) {
        return root;
    }

    TreeNode* left = lowestCommonAncestor(root->left, p, q);
    TreeNode* right = lowestCommonAncestor(root->right, p, q);

    if (left != nullptr && right != nullptr) {
        return root;
    }

    return left != nullptr ? left : right;
}

// BINARY TREE MAXIMUM PATH SUM (optimal) --> O(n) time and O(h) space
int maxSum = INT_MIN;

int maxGain(TreeNode* node) {
    if (node == nullptr) {
        return 0;
    }

    int left = max(maxGain(node->left), 0);
    int right = max(maxGain(node->right), 0);

    maxSum = max(maxSum, left + right + node->val);

    return node->val + max(left, right);
}

int maxPathSum(TreeNode* root) {
    maxGain(root);
    return maxSum;
}

// SERIALIZE AND DESERIALIZE BINARY TREE (optimal) --> O(n) time and O(h) space
class Codec {
public:
    string serialize(TreeNode* root) {
        if (root == nullptr) {
            return "null";
        }

        return to_string(root->val) + "," + serialize(root->left) + "," + serialize(root->right);
    }

    TreeNode* deserialize(string data) {
        int index = 0;

        return dfs(data, index);
    }

private:
    TreeNode* dfs(const string& data, int& index) {
        if (index >= data.length()) {
            return nullptr;
        }

        int comma = data.find(',', index);
        string val = data.substr(index, comma - index);
        index = comma + 1;

        if (val == "null") {
            return nullptr;
        }

        TreeNode* node = new TreeNode(stoi(val));
        node->left = dfs(data, index);
        node->right = dfs(data, index);

        return node;
    }
};

// CLONE GRAPH (optimal) --> O(v + e) time and O(v) space
unordered_map<Node*, Node*> mp;

Node* cloneGraph(Node* node) {
    if (node == nullptr) {
        return nullptr;
    }

    if (mp.count(node)) {
        return mp[node];
    }

    Node* clone = new Node(node->val);
    mp[node] = clone;

    for (Node* neighbor : node->neighbors) {
        node->neighbors.push_back(cloneGraph(neighbor));
    }

    return clone;
}

// FLOOD FILL (optimal) --> O(r.c) time and O(r.c) space
void dfsFloodFill(vector<vector<int>>& image, int r, int c, int oldColor, int newColor) {
    if (r < 0 || r >= image.size() || c < 0 || c >= image.size()) {
        return;
    }

    if (image[r][c] != oldColor) {
        return;
    }

    image[r][c] = newColor;

    dfsFloodFill(image, r - 1, c, oldColor, newColor);
    dfsFloodFill(image, r + 1, c, oldColor, newColor);
    dfsFloodFill(image, r, c - 1, oldColor, newColor);
    dfsFloodFill(image, r, c + 1, oldColor, newColor);
}

vector<vector<int>> floodFill(vector<vector<int>>& image, int sr, int sc, int color) {
    int oldColor = image[sr][sc];

    if (oldColor == color) {
        return image;
    }

    dfsFloodFill(image, sr, sc, oldColor, color);

    return image;
}

// NUMBER OF ISLANDS (optimal) --> O(r.c) time and O(r.c) space
void dfsIsland(vector<vector<char>>& grid, int r, int c) {
    if (r < 0 || r >= grid.size() || c < 0 || c >= grid[0].size()) {
        return;
    }

    if (grid[r][c] == '0') {
        return;
    }

    grid[r][c] = '0';

    dfsIsland(grid, r - 1, c);
    dfsIsland(grid, r + 1, c);
    dfsIsland(grid, r, c - 1);
    dfsIsland(grid, r, c + 1);
}

int numIsland(vector<vector<char>>& grid, int r, int c) {
    int count = 0;

    for (int r = 0; r < grid.size(); r++) {
        for (int c = 0; c < grid[0].size(); c++) {
            if (grid[r][c] == '0') {
                continue;
            }

            count++;

            dfsIsland(grid, r, c);
        }
    }

    return count;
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

    // VALID BINARY SEARCH
    TreeNode* root3 = new TreeNode(2);
    root3->left = new TreeNode(1);
    root3->right = new TreeNode(3);
    cout << "Is valid BST: " << (isValidBST(root3) ? "Yes" : "No") << endl;

    delete root3->right;
    delete root3->left;
    delete root3;

    // BINARY TREE TILT
    TreeNode* root4 = new TreeNode(1);
    root4->left = new TreeNode(2);
    root4->right = new TreeNode(3);
    cout << "Total tilt of the binary tree is: " << findTilt(root4) << endl;

    delete root4->right;
    delete root4->left;
    delete root4;

    // DIAMETER OF A BINARY TREE
    TreeNode* root5 = new TreeNode(1);
    root5->left = new TreeNode(2);
    root5->right = new TreeNode(3);
    root5->left->left = new TreeNode(4);
    root5->left->right = new TreeNode(5);

    cout << "Diameter of the binary tree is: " << diameterOfABinaryTree(root5) << endl;

    delete root5->left->right;
    delete root5->left->left;
    delete root5->right;
    delete root5->left;
    delete root5;

    // PATH SUM II
    TreeNode* root6 = new TreeNode(5);
    root6->left = new TreeNode(4);
    root6->right = new TreeNode(8);
    root6->left->left = new TreeNode(11);
    root6->right->left = new TreeNode(13);
    root6->right->right = new TreeNode(4);
    root6->left->left->left = new TreeNode(7);
    root6->left->left->right = new TreeNode(2);
    root6->right->right->right = new TreeNode(1);

    vector<vector<int>> result = pathSum2(root6, 22);
    cout << "Paths with sum 22:" << endl;
    for (const auto& path : result) {
        cout << "[";
        for (int i = 0; i < path.size(); ++i) {
            cout << path[i];
            if (i < path.size() - 1) cout << ", ";
        }
        cout << "]" << endl;
    }

    delete root6->right->right->right;
    delete root6->left->left->right;
    delete root6->left->left->left;
    delete root6->right->right;
    delete root6->right->left;
    delete root6->left->left;
    delete root6->right;
    delete root6->left;
    delete root6;

    // LOMGEST UNIVALUE PATH
    TreeNode* root7 = new TreeNode(5);
    root7->left = new TreeNode(4);
    root7->right = new TreeNode(5);
    root7->left->left = new TreeNode(1);
    root7->left->right = new TreeNode(1);
    root7->right->right = new TreeNode(5);

    cout << "Longest Univalue Path: " << longestUnivaluePath(root7) << endl;

    delete root7->right->right;
    delete root7->left->right;
    delete root7->left->left;
    delete root7->right;
    delete root7->left;
    delete root7;

    // INVERT BINARY TREE
    TreeNode* root8 = new TreeNode(4);
    root8->left = new TreeNode(2);
    root8->right = new TreeNode(7);
    root8->left->left = new TreeNode(1);
    root8->left->right = new TreeNode(3);
    root8->right->left = new TreeNode(6);
    root8->right->right = new TreeNode(9);

    TreeNode* invertedRoot = invertBinaryTree(root8);
    cout << "Inverted Binary Tree Root: " << invertedRoot->val << endl;

    delete invertedRoot->right->right;
    delete invertedRoot->right->left;
    delete invertedRoot->left->right;
    delete invertedRoot->left->left;
    delete invertedRoot->right;
    delete invertedRoot->left;
    delete invertedRoot;

    // SAME TREE
    TreeNode* root9a = new TreeNode(1);
    root9a->left = new TreeNode(2);
    TreeNode* root9b = new TreeNode(1);
    root9b->left = new TreeNode(2);

    cout << "Are the two trees the same: " << (isSameTree(root9a, root9b) ? "Yes" : "No") << endl;

    delete root9a->left;
    delete root9a;
    delete root9b->left;
    delete root9b;

    // LOWEST COMMON ANCESTOR OF A BINARY TREE
    TreeNode* root10 = new TreeNode(3);
    root10->left = new TreeNode(5);
    root10->right = new TreeNode(1);
    root10->left->left = new TreeNode(6);
    root10->left->right = new TreeNode(2);
    root10->right->left = new TreeNode(0);
    root10->right->right = new TreeNode(8);

    TreeNode* lca = lowestCommonAncestor(root10, root10->left, root10->right);
    cout << "Lowest Common Ancestor of 5 and 1: " << lca->val << endl;

    delete root10->right->right;
    delete root10->right->left;
    delete root10->left->right;
    delete root10->left->left;
    delete root10->right;
    delete root10->left;
    delete root10;

    // BINARY TREE MAXIMUM PATH SUM
    TreeNode* root11 = new TreeNode(-10);
    root11->left = new TreeNode(9);
    root11->right = new TreeNode(20);
    root11->right->left = new TreeNode(15);
    root11->right->right = new TreeNode(7);

    cout << "Maximum Path Sum: " << maxPathSum(root11) << endl;

    delete root11->right->right;
    delete root11->right->left;
    delete root11->right;
    delete root11->left;
    delete root11;

    // SERIALIZE AND DESERIALIZE BINARY TREE
    Codec codec;
    TreeNode* root12 = new TreeNode(1);
    root12->left = new TreeNode(2);
    root12->right = new TreeNode(3);
    root12->right->left = new TreeNode(4);
    root12->right->right = new TreeNode(5);
    string serialized = codec.serialize(root12);
    TreeNode* deserialized = codec.deserialize(serialized);

    cout << "Serialized Tree: " << serialized << endl;

    delete deserialized->right->right;
    delete deserialized->right->left;
    delete deserialized->right;
    delete deserialized->left;
    delete deserialized;

    // CLONE GRAPH
    Node* node1 = new Node(1);
    Node* node2 = new Node(2);
    Node* node3 = new Node(3);
    node1->neighbors.push_back(node2);
    node1->neighbors.push_back(node3);
    node2->neighbors.push_back(node1);
    node3->neighbors.push_back(node1);

    Node* copiedGraph = cloneGraph(node1);
    cout << "Copied Graph Node Value: " << copiedGraph->val << endl;

    delete copiedGraph->neighbors[1];
    delete copiedGraph->neighbors[0];
    delete copiedGraph;

    // FLOOD FILL
    vector<vector<int>> image = {{1, 1, 1}, {1, 1, 0}, {1, 0, 1}};
    vector<vector<int>> filledImage = floodFill(image, 1, 1, 2);
    cout << "Flood Filled Image:" << endl;

    for (const auto& row : filledImage) {
        for (int pixel : row) {
            cout << pixel << " ";
        }
        cout << endl;
    }

    // NUMBER OF ISLANDS
    vector<vector<char>> grid = {{'1', '1', '0', '0', '0'},
                                 {'1', '1', '0', '0', '0'},
                                 {'0', '0', '1', '0', '0'},
                                 {'0', '0', '0', '1', '1'}};

    int islandCount = numIsland(grid, grid.size(), grid[0].size());
    cout << "Number of Islands: " << islandCount << endl;
}
