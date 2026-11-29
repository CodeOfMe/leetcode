// 508. Find Most Frequent Subtree Sum
#include "common.h"

// 寻找二叉树中频率最高的子树和。
// 后序遍历计算每个节点为根的子树和，用哈希表统计每个和的出现频率，
// 最后返回频率最高的所有子树和。

static int countNodes(struct TreeNode* n) {
    return n ? 1 + countNodes(n->left) + countNodes(n->right) : 0;
}

// 后序遍历，把每个子树和写入 all[]，cnt 累加
static int collect(struct TreeNode* node, int* all, int* cnt) {
    if (!node) return 0;
    int sm = collect(node->left, all, cnt) + collect(node->right, all, cnt) + node->val;
    all[(*cnt)++] = sm;
    return sm;
}

// 开放寻址线性探测哈希表：key 存子树和，val 存频率（0 表示空槽）
#define HS 32768
static unsigned int hs_hash(int k) { return (unsigned int)((long long)k + 1000000007) % HS; }

int* findFrequentTreeSum(struct TreeNode* root, int* returnSize) {
    if (!root) { *returnSize = 0; return (int*)malloc(sizeof(int)); }

    int total = countNodes(root);
    int* all = (int*)malloc(sizeof(int) * total);
    int cnt = 0;
    collect(root, all, &cnt);

    int* key = (int*)malloc(sizeof(int) * HS);
    int* freq = (int*)calloc(HS, sizeof(int));
    int* distinct = (int*)malloc(sizeof(int) * total);
    int dcnt = 0;

    int mx = 0;
    for (int i = 0; i < cnt; i++) {
        unsigned int p = hs_hash(all[i]);
        while (freq[p] != 0) {
            if (key[p] == all[i]) { freq[p]++; break; }
            p = (p + 1) % HS;
        }
        if (freq[p] == 0) { key[p] = all[i]; freq[p] = 1; distinct[dcnt++] = (int)p; }
        if (freq[p] > mx) mx = freq[p];
    }

    int* res = (int*)malloc(sizeof(int) * dcnt);
    int rs = 0;
    for (int i = 0; i < dcnt; i++) {
        unsigned int p = (unsigned int)distinct[i];
        if (freq[p] == mx) res[rs++] = key[p];
    }
    *returnSize = rs;

    free(all); free(key); free(freq); free(distinct);
    return res;
}
