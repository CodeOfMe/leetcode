// 865. Smallest Subtree with all the Deepest Nodes
#include "common.h"

// 用小整数集合忠实还原 Python 的“值集合”算法（值可重复，故集合去重）
typedef struct { int a[512]; int n; } ISet;
static int set_has(ISet* s, int v) {
    for (int i = 0; i < s->n; i++) if (s->a[i] == v) return 1;
    return 0;
}
static void set_add(ISet* s, int v) {
    if (!set_has(s, v) && s->n < 512) s->a[s->n++] = v;
}
// subset 是否被 total 完全包含（total & subset == subset）
static int set_covers(ISet* total, ISet* subset) {
    for (int i = 0; i < subset->n; i++) if (!set_has(total, subset->a[i])) return 0;
    return 1;
}

static int maxDepth;           // self.l
static ISet deepest;           // self.nodes：最深叶子节点值集合
static struct TreeNode* result; // self.res

// 第一次 DFS：记录最大深度及该深度上所有节点值
static void dfs(struct TreeNode* node, int l) {
    if (node) {
        if (l > maxDepth) {
            deepest.n = 0;
            set_add(&deepest, node->val);
            maxDepth = l;
        } else if (l == maxDepth) {
            set_add(&deepest, node->val);
        }
        dfs(node->left, l + 1);
        dfs(node->right, l + 1);
    }
}

// 第二次 DFS：返回子树里的值集合；当某子树已覆盖全部最深值时记录答案并清空
static ISet dfs2(struct TreeNode* node) {
    ISet total; total.n = 0;
    if (!node) return total;
    ISet l = dfs2(node->left);
    ISet r = dfs2(node->right);
    for (int i = 0; i < l.n; i++) set_add(&total, l.a[i]);
    for (int i = 0; i < r.n; i++) set_add(&total, r.a[i]);
    set_add(&total, node->val);
    if (set_covers(&total, &deepest)) {
        result = node;   // 当前节点是包含全部最深叶子的最小子树根
        total.n = 0;
    }
    return total;
}

struct TreeNode* subtreeWithAllDeepest(struct TreeNode* root) {
    maxDepth = 0; deepest.n = 0; result = NULL;
    dfs(root, 0);
    dfs2(root);
    return result;
}
