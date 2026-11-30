// 427. Construct Quad Tree
#include "common.h"

// 四叉树节点：val/isLeaf 为布尔，非叶子有四个子区域
class Node {
public:
    bool val;
    bool isLeaf;
    Node* topLeft;
    Node* topRight;
    Node* bottomLeft;
    Node* bottomRight;

    Node() {
        val = false;
        isLeaf = false;
        topLeft = NULL;
        topRight = NULL;
        bottomLeft = NULL;
        bottomRight = NULL;
    }

    Node(bool _val, bool _isLeaf) {
        val = _val;
        isLeaf = _isLeaf;
        topLeft = NULL;
        topRight = NULL;
        bottomLeft = NULL;
        bottomRight = NULL;
    }

    Node(bool _val, bool _isLeaf, Node* _topLeft, Node* _topRight, Node* _bottomLeft, Node* _bottomRight) {
        val = _val;
        isLeaf = _isLeaf;
        topLeft = _topLeft;
        topRight = _topRight;
        bottomLeft = _bottomLeft;
        bottomRight = _bottomRight;
    }
};

class Solution {
public:
    // 深度优先递归构建四叉树：边长为 1 时返回叶子；否则递归四个象限，
    // 若四个子节点都是叶子且值相同则合并成一个叶子，否则返回非叶子节点
    Node* construct(vector<vector<int>>& grid) {
        if (!grid.empty())
            return dfs(grid, 0, 0, (int)grid.size());
        return NULL;
    }

private:
    Node* dfs(vector<vector<int>>& grid, int x, int y, int l) {
        if (l == 1) {
            // 当前子区域只有一个元素，返回叶子结点
            return new Node(grid[x][y] == 1, true, NULL, NULL, NULL, NULL);
        }
        Node* tLeft = dfs(grid, x, y, l / 2);            // 左上
        Node* tRight = dfs(grid, x, y + l / 2, l / 2);   // 右上
        Node* bLeft = dfs(grid, x + l / 2, y, l / 2);    // 左下
        Node* bRight = dfs(grid, x + l / 2, y + l / 2, l / 2); // 右下

        bool value = tLeft->val || tRight->val || bLeft->val || bRight->val; // 当前子树的值

        if (tLeft->isLeaf && tRight->isLeaf && bLeft->isLeaf && bRight->isLeaf &&
            tLeft->val == tRight->val && tLeft->val == bLeft->val && tLeft->val == bRight->val) {
            // 所有子节点都是叶子且值相同，合并为一个叶子结点
            return new Node(value, true, NULL, NULL, NULL, NULL);
        } else {
            // 否则返回非叶子结点
            return new Node(value, false, tLeft, tRight, bLeft, bRight);
        }
    }
};
