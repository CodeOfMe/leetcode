// 100. Same Tree
#include "common.h"

// 递归比较两棵树的每个节点：都为空则相同；都非空则比较值与左右子树；
// 一空一非空则不同。
bool isSameTree(struct TreeNode* p, struct TreeNode* q) {
    if (!p && !q) return true;
    if (p && q) {
        return p->val == q->val &&
               isSameTree(p->left, q->left) &&
               isSameTree(p->right, q->right);
    }
    return false;
}
