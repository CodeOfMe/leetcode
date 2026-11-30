// 1003. Check If Word Is Valid After Substitutions
#include "common.h"

class Solution {
public:
    // 判断字符串 S 是否由合法的 "abc" 子串组成（栈模拟）
    bool isValid(string S) {
        vector<char> stack;
        for (char ch : S) {
            if (ch == 'c') {
                // 检查栈顶两个元素是否为 'a' 和 'b'
                if (stack.size() < 2 || stack[stack.size() - 2] != 'a' || stack[stack.size() - 1] != 'b')
                    return false;
                stack.pop_back(); // 弹出栈顶的 'b'
                stack.pop_back(); // 再弹出栈顶的 'a'
            } else {
                stack.push_back(ch); // 其他字符直接入栈
            }
        }
        return stack.empty(); // 栈为空则表示所有合法子串匹配成功
    }
};
