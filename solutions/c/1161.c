// 1161. Maximum Level Sum of a Binary Tree
#include "common.h"

// 层序遍历，返回层和最大的那一层的编号（同和时取最小层号）
int maxLevelSum(struct TreeNode* root) {
    if (!root) return 0;
    // 用数组作队列做 BFS
    int cap = 1024, head = 0, tail = 0;
    struct TreeNode** q = (struct TreeNode**)malloc(sizeof(struct TreeNode*) * cap);
    q[tail++] = root;
    int level = 0;
    int bestSum = INT_MIN, bestLevel = 1;
    while (head < tail) {
        int cnt = tail - head; // 当前层节点数
        long long s = 0;
        for (int i = 0; i < cnt; i++) {
            struct TreeNode* node = q[head++];
            s += node->val;
            if (tail + 2 > cap) { cap *= 2; q = (struct TreeNode**)realloc(q, sizeof(struct TreeNode*) * cap); }
            if (node->left) q[tail++] = node->left;
            if (node->right) q[tail++] = node->right;
        }
        level++;
        // 只在严格更大时更新，保证同和取最小层号
        if (s > bestSum) { bestSum = (int)s; bestLevel = level; }
    }
    free(q);
    return bestLevel;
}
