// 1022. Sum of Root To Leaf Binary Numbers
#include "common.h"
struct TreeNode { int val; TreeNode *left; TreeNode *right; TreeNode(int x) : val(x), left(NULL), right(NULL) {} };

class Solution {
public:
    // 递归：num=(num<<1)+val 累加路径二进制值；叶子返回该值，内部节点返回左右子之和，逐层 mod 1e9+7。
    long long dfs(TreeNode* r, long long num) {
        if (!r) return 0;
        num = (num << 1) + r->val;
        long long res;
        if (r->left || r->right) res = dfs(r->left, num) + dfs(r->right, num);
        else res = num;
        return res % 1000000007LL;
    }
    int sumRootToLeaf(TreeNode* r) {
        return (int)dfs(r, 0);
    }
};
