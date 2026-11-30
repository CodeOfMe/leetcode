// 662. Maximum Width of Binary Tree
#include "common.h"

// 广度优先逐层遍历，给每个节点按“堆下标”编号（左孩子=2*i-1，右孩子=2*i）。
// 每层的宽度 = 该层最右节点编号 - 最左节点编号 + 1，取所有层的最大值。
int widthOfBinaryTree(struct TreeNode* root) {
    if (!root) return 0;
    // 队列保存节点与其编号；数组容量给足（满树规模）。
    int cap = 1 << 14;
    struct TreeNode** q = (struct TreeNode**)malloc(sizeof(struct TreeNode*) * cap);
    long* idx = (long*)malloc(sizeof(long) * cap);
    int head = 0, tail = 0;
    q[tail] = root; idx[tail] = 1; tail++;
    long res = 0;
    while (head < tail) {
        int levelSize = tail - head;
        long mn = idx[head], mx = idx[tail - 1];
        if (mx - mn + 1 > res) res = mx - mn + 1;
        for (int i = 0; i < levelSize; i++) {
            struct TreeNode* node = q[head];
            long pos = idx[head];
            head++;
            if (node->left) { q[tail] = node->left; idx[tail] = pos * 2 - 1; tail++; }
            if (node->right) { q[tail] = node->right; idx[tail] = pos * 2; tail++; }
        }
    }
    free(q);
    free(idx);
    return (int)res;
}
