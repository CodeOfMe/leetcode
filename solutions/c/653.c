// 653. Two Sum IV - Input is a BST
#include "common.h"

// 深度优先遍历，哈希集合记录已访问节点值；若存在两数之和为 k 则返回 true
static int found = 0;

// 用开放寻址线性探测哈希表存储已访问的节点值
static long long key_hash(int k) { return (long long)(k + 1000000007) % 8192; }

static int hashHas(int hk[], int hv[], int key) {
    long long p = key_hash(key);
    while (hv[p] != -1) {
        if (hk[p] == key) return 1;
        p = (p + 1) % 8192;
    }
    return 0;
}

static void hashAdd(int hk[], int hv[], int key) {
    long long p = key_hash(key);
    while (hv[p] != -1) p = (p + 1) % 8192;
    hk[p] = key; hv[p] = 1;
}

static void dfs(struct TreeNode* node, int k, int hk[], int hv[]) {
    if (!node || found) return;
    int diff = k - node->val;
    if (hashHas(hk, hv, diff)) { found = 1; return; }
    hashAdd(hk, hv, node->val);
    dfs(node->left, k, hk, hv);
    dfs(node->right, k, hk, hv);
}

bool findTarget(struct TreeNode* root, int k) {
    static int hk[8192], hv[8192];
    for (int i = 0; i < 8192; i++) { hk[i] = 0; hv[i] = -1; }
    found = 0;
    dfs(root, k, hk, hv);
    return found;
}
