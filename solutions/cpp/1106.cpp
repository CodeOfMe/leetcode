// 1106. 解析布尔表达式
#include "common.h"
#include <variant>
class Solution {
public:
    // 解析布尔表达式并返回结果。
    // expression: 字符串形式的布尔表达式，包含 't','f','&','|','!'
    bool parseBoolExpr(string expression) {
        // 用 variant 表达栈中元素：char 表示运算符或左括号，bool 表示已求值的值
        vector<std::variant<char, bool>> stack;

        for (char c : expression) {
            if (c == ')') {
                // 遇到右括号：弹出缓存列表中的元素并计算结果
                vector<bool> cache;
                while (!std::holds_alternative<char>(stack.back()) ||
                       std::get<char>(stack.back()) != '(') {
                    cache.push_back(std::get<bool>(stack.back()));
                    stack.pop_back();
                }
                stack.pop_back();  // 弹出 '('
                char cur = std::get<char>(stack.back());
                stack.pop_back();
                if (cur == '&') {
                    bool all = true;
                    for (bool b : cache) if (!b) { all = false; break; }
                    stack.push_back(all);
                } else if (cur == '|') {
                    bool any = false;
                    for (bool b : cache) if (b) { any = true; break; }
                    stack.push_back(any);
                } else {  // cur == '!'
                    bool v = cache.back();
                    cache.pop_back();
                    stack.push_back(!v);
                }
            } else if (c != ',') {
                // 非逗号字符：'t'/'f' 转布尔值，其它作为运算符或 '(' 压入
                if (c == 't') stack.push_back(true);
                else if (c == 'f') stack.push_back(false);
                else stack.push_back(c);
            }
        }

        bool ans = std::get<bool>(stack.back());
        return ans;
    }
};
