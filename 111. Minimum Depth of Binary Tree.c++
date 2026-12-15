/*
# 111. Minimum Depth of Binary Tree

- **Difficulty:** Easy
- **Topic:** Tree, Depth-First Search, Breadth-First Search, Binary Tree
- **Language:** C++ (C++20)
- **LeetCode Link:** [Minimum Depth of Binary Tree](https://leetcode.com/problems/minimum-depth-of-binary-tree/)

## Problem Statement
Given a binary tree, find its **minimum depth**.
The **minimum depth** is the number of nodes along the shortest path from the root node down to the nearest leaf node.
*Note:* A leaf is a node with no children.

## Intuition & Approach
1. **Level-Order Traversal (BFS) for Earliest Leaf:** Because minimum depth looks for the *nearest* leaf node, breadth-first search explores nodes level by level (`minLevel` starting at `1` for `root`). The very first node encountered with both `left == nullptr` and `right == nullptr` guarantees the shortest root-to-leaf path, allowing immediate early return without scanning deeper levels.
2. **Level Snapshot & Child Enqueue:** At each level, fix `size = static_cast<int>(ssize(q))` before popping `size` nodes so only the current level's nodes are processed before incrementing `minLevel`. Enqueue non-null left and right children for the next level.

## Complexity Analysis
- **Time Complexity:** $O(N)$ worst-case (e.g., a skewed tree where the single leaf is at depth $N$), though often much faster due to early exit at the shallowest leaf.
- **Space Complexity:** $O(W)$ where $W$ is the maximum width of the binary tree ($O(N)$ worst-case in a complete binary tree's bottom level).
*/

#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode* left, TreeNode* right) : val(x), left(left), right(right) {}
};

class Solution {
public:
    int minDepth(TreeNode* root) {
        if (root == nullptr) return 0;

        queue<TreeNode*> q;
        q.push(root);

        int minLevel = 1;

        while (!q.empty()) {
            int size = static_cast<int>(ssize(q));

            for (int i = 0; i < size; i++) {
                TreeNode* node = q.front();
                q.pop();

                if (node->left == nullptr && node->right == nullptr)
                    return minLevel;

                if (node->left != nullptr)
                    q.push(node->left);

                if (node->right != nullptr)
                    q.push(node->right);
            }

            minLevel++;
        }

        return minLevel;
    }
};

int main() {
    Solution sol;
    TreeNode* root = new TreeNode(
        3,
        new TreeNode(9),
        new TreeNode(20, new TreeNode(15), new TreeNode(7))
    );
    cout << sol.minDepth(root) << endl;

    TreeNode* skewed = new TreeNode(
        2,
        nullptr,
        new TreeNode(3, nullptr, new TreeNode(4, nullptr, new TreeNode(5, nullptr, new TreeNode(6))))
    );
    cout << sol.minDepth(skewed) << endl;
    return 0;
}