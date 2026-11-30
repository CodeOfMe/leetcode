// 449. Serialize and Deserialize BST
#include "common.h"
struct TreeNode { int val; TreeNode *left; TreeNode *right; TreeNode(int x) : val(x), left(NULL), right(NULL) {} };

class Codec {
public:
    // 前序遍历序列化，用空格分隔；BST 的前序序列可唯一重建。
    void ser(TreeNode* r, string& s) {
        if (!r) return;
        s += to_string(r->val); s += ' ';
        ser(r->left, s);
        ser(r->right, s);
    }
    string serialize(TreeNode* root) {
        string s; ser(root, s); return s;
    }

    // 按前序重建，每个节点值需不超过上界 upper
    TreeNode* build(vector<int>& a, int& i, long long upper) {
        if (i >= (int)a.size()) return NULL;
        int v = a[i];
        if ((long long)v > upper) return NULL;
        TreeNode* node = new TreeNode(v);
        i++;
        node->left = build(a, i, v);
        node->right = build(a, i, upper);
        return node;
    }
    TreeNode* deserialize(string data) {
        vector<int> a;
        int i = 0, n = (int)data.size();
        while (i < n) {
            while (i < n && data[i] == ' ') i++;
            if (i >= n) break;
            int sign = 1;
            if (data[i] == '-') { sign = -1; i++; }
            int v = 0;
            while (i < n && data[i] >= '0' && data[i] <= '9') { v = v * 10 + (data[i] - '0'); i++; }
            a.push_back(sign * v);
        }
        int idx = 0;
        return build(a, idx, LLONG_MAX);
    }
};
