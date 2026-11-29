// 729. My Calendar I
#include "common.h"
// 二叉树节点：保存区间 [s, e)
struct Node {
    int s, e;
    Node* left;
    Node* right;
    Node(int start, int end) : s(start), e(end), left(nullptr), right(nullptr) {}
};

class MyCalendar {
private:
    Node* root;

    // 辅助函数：递归地在二叉搜索树中预定时间
    bool book_helper(int s, int e, Node* node) {
        if (s >= node->e) {
            // 新区间在当前节点之后
            if (node->right) {
                return book_helper(s, e, node->right);
            } else {
                node->right = new Node(s, e);
                return true;
            }
        } else if (e <= node->s) {
            // 新区间在当前节点之前
            if (node->left) {
                return book_helper(s, e, node->left);
            } else {
                node->left = new Node(s, e);
                return true;
            }
        } else {
            return false;  // 时间冲突
        }
    }

public:
    MyCalendar() : root(nullptr) {}

    bool book(int start, int end) {
        if (!root) {
            root = new Node(start, end);  // 根节点为空则初始化
            return true;
        }
        return book_helper(start, end, root);
    }
};
