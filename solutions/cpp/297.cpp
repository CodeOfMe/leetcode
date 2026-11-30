// 297. Serialize and Deserialize Binary Tree
#include "common.h"
struct TreeNode { int val; TreeNode *left; TreeNode *right; TreeNode(int x) : val(x), left(NULL), right(NULL) {} };

class Codec {
public:
    // 层序 BFS：遇空节点写 "null#"，否则写 "val#"，与 Python 串格式一致。
    string serialize(TreeNode* root) {
        if (!root) return "";
        string s;
        deque<TreeNode*> q{root};
        while (!q.empty()) {
            TreeNode* node = q.front(); q.pop_front();
            if (!node) {
                s += "null#";
            } else {
                s += to_string(node->val); s += "#";
                q.push_back(node->left);
                q.push_back(node->right);
            }
        }
        return s;
    }

    // 按 '#' 切分后按层序重建。
    TreeNode* deserialize(string data) {
        if (data.empty()) return NULL;
        deque<string> tok;
        string cur;
        for (char c : data) {
            if (c == '#') { tok.push_back(cur); cur.clear(); }
            else cur += c;
        }
        TreeNode* root = new TreeNode(stoi(tok.front())); tok.pop_front();
        deque<TreeNode*> q{root};
        while (!q.empty()) {
            TreeNode* node = q.front(); q.pop_front();
            string l = tok.front(); tok.pop_front();
            string r = tok.front(); tok.pop_front();
            if (l != "null") {
                node->left = new TreeNode(stoi(l));
                q.push_back(node->left);
            }
            if (r != "null") {
                node->right = new TreeNode(stoi(r));
                q.push_back(node->right);
            }
        }
        return root;
    }
};
