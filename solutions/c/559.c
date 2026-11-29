// 559. Maximum Depth of N-ary Tree
#include "common.h"

// N 叉树节点：children 为子节点数组
struct Node {
    int val;
    struct Node** children;
    int childrenSize;
};

// 递归求最大深度：叶子返回 1，否则 1 + 各子树最大深度
int maxDepth(struct Node* root) {
    if (!root) return 0;
    int best = 1;  // 当前层至少贡献 1
    for (int i = 0; i < root->childrenSize; i++) {
        int d = maxDepth(root->children[i]) + 1;
        if (d > best) best = d;
    }
    return best;
}
