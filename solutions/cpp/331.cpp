// 331. Verify Preorder Serialization of a Binary Tree
#include "common.h"

class Solution {
public:
    // 判断前序序列化（逗号分隔，'#' 表示空节点）能否构成有效二叉树
    bool isValidSerialization(string preorder) {
        vector<string> stack;

        // 按逗号切分 token
        vector<string> tokens;
        string cur;
        for (char c : preorder) {
            if (c == ',') { tokens.push_back(cur); cur.clear(); }
            else cur.push_back(c);
        }
        tokens.push_back(cur);

        for (const string& tok : tokens) {
            // 将当前 token 压入栈中
            stack.push_back(tok);

            // 当栈顶两个元素都是 '#' 时，凑成一个完整子树，进行归约
            while (stack.size() > 1 && stack[stack.size() - 1] == "#" && stack[stack.size() - 2] == "#") {
                stack.pop_back(); // 弹出栈顶的两个 '#'
                stack.pop_back();

                // 如果此时栈为空，则当前序列无法构成有效二叉树
                if (stack.empty()) return false;

                stack.pop_back();            // 弹出父节点
                stack.push_back("#");        // 压入 '#' 表示该节点的子树已处理完
            }
        }

        // 最终栈只应剩下一个 '#'，说明可构成有效二叉树
        return stack.size() == 1 && stack[0] == "#";
    }
};
