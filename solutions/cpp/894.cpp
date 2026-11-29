// 894. All Possible Full Binary Trees
#include "common.h"
struct TreeNode { int val; TreeNode *left; TreeNode *right; TreeNode(int x) : val(x), left(nullptr), right(nullptr) {} };
class Solution {
public:
    // 生成结点数为 n 的所有满二叉树
    vector<TreeNode*> constr(int n) {
        vector<TreeNode*> res;
        if (n == 1) { res.push_back(new TreeNode(0)); return res; }   // 单叶
        for (int i = 1; i < n; i += 2) {                // 左子树 i 个，右子树 n-i-1 个
            vector<TreeNode*> ls = constr(i);
            vector<TreeNode*> rs = constr(n - i - 1);
            for (TreeNode* l : ls)
                for (TreeNode* r : rs) {
                    TreeNode* m = new TreeNode(0);
                    m->left = l; m->right = r;          // 各树共享子节点引用，评测如此
                    res.push_back(m);
                }
        }
        return res;
    }

    vector<TreeNode*> allPossibleFBT(int n) { return constr(n); }
};
