// 427. Construct Quad Tree
#include "common.h"

// 四叉树节点
struct Node {
    bool val;
    bool isLeaf;
    struct Node* topLeft;
    struct Node* topRight;
    struct Node* bottomLeft;
    struct Node* bottomRight;
};

static struct Node* dfs(int** grid, int x, int y, int l) {
    if (l == 1) {
        // 当前子区域只有一个元素，返回叶子结点
        struct Node* nd = (struct Node*)malloc(sizeof(struct Node));
        nd->val = grid[x][y] == 1;
        nd->isLeaf = true;
        nd->topLeft = nd->topRight = nd->bottomLeft = nd->bottomRight = NULL;
        return nd;
    }
    int h = l / 2;
    struct Node* tLeft = dfs(grid, x, y, h);          // 左上
    struct Node* tRight = dfs(grid, x, y + h, h);     // 右上
    struct Node* bLeft = dfs(grid, x + h, y, h);      // 左下
    struct Node* bRight = dfs(grid, x + h, y + h, h); // 右下

    bool value = tLeft->val || tRight->val || bLeft->val || bRight->val;

    if (tLeft->isLeaf && tRight->isLeaf && bLeft->isLeaf && bRight->isLeaf &&
        tLeft->val == tRight->val && tLeft->val == bLeft->val && tLeft->val == bRight->val) {
        // 所有子节点都是叶子且值相同，合并为一个叶子结点
        struct Node* nd = (struct Node*)malloc(sizeof(struct Node));
        nd->val = value;
        nd->isLeaf = true;
        nd->topLeft = nd->topRight = nd->bottomLeft = nd->bottomRight = NULL;
        return nd;
    } else {
        // 否则返回非叶子结点
        struct Node* nd = (struct Node*)malloc(sizeof(struct Node));
        nd->val = value;
        nd->isLeaf = false;
        nd->topLeft = tLeft;
        nd->topRight = tRight;
        nd->bottomLeft = bLeft;
        nd->bottomRight = bRight;
        return nd;
    }
}

struct Node* construct(int** grid, int gridSize, int* gridColSize) {
    if (gridSize == 0) return NULL;
    return dfs(grid, 0, 0, gridSize);
}
