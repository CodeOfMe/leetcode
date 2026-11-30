// 968. 监控二叉树 (Binary Tree Cameras)
#include "common.h"

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

class Solution {
    int res = 0; // 记录所需摄像头数量

    // 深度优先搜索，返回状态: 0=未覆盖 1=有摄像头 2=已被覆盖
    int dfs(TreeNode* root) {
        if (!root) return 2; // 空节点，状态为可覆盖

        int left = dfs(root->left);
        int right = dfs(root->right);

        // 左右子树中有未覆盖的，需要装一个摄像头
        if (left == 0 || right == 0) { res += 1; return 1; }
        // 左右子树至少有一个装了摄像头，当前节点被覆盖
        if (left == 1 || right == 1) return 2;
        // 否则当前节点未被覆盖
        return 0;
    }
public:
    // 计算最少需要安装的摄像头数量以覆盖所有节点
    int minCameraCover(TreeNode* root) {
        res = 0;
        // 根节点自身未被覆盖时需额外增加一个摄像头
        return (dfs(root) == 0) + res;
    }
};
