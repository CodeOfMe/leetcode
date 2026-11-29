// 919. Complete Binary Tree Inserter
#include "common.h"

struct TreeNode { int val; TreeNode *left; TreeNode *right; TreeNode(int x) : val(x), left(NULL), right(NULL) {} };

class CBTInserter {
public:
    vector<TreeNode*> arr;   // 层序数组，下标 i 的孩子在 2i+1 / 2i+2

    CBTInserter(TreeNode* root) {
        // 广度优先收集已有节点，构建自底向上的完全二叉树表示
        deque<TreeNode*> q; q.push_back(root);
        while (!q.empty()) {
            TreeNode* node = q.front(); q.pop_front();
            arr.push_back(node);
            if (node->left) q.push_back(node->left);
            if (node->right) q.push_back(node->right);
        }
    }

    int insert(int v) {
        TreeNode* parent = arr[(arr.size() - 1) / 2];
        TreeNode* child = new TreeNode(v);
        if (arr.size() % 2 == 0) parent->right = child;   // 偶数填右孩子
        else parent->left = child;                        // 否则填左孩子
        arr.push_back(child);
        return parent->val;
    }

    TreeNode* get_root() { return arr[0]; }
};
