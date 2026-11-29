// 71. Simplify Path
#include "common.h"
class Solution {
public:
    string simplifyPath(string path) {
        // 按 '/' 切分，用栈处理 '.' 与 '..'
        vector<string> stack;
        string cur;
        auto flush = [&]() {
            if (cur == "..") {
                if (!stack.empty()) stack.pop_back();
            } else if (!cur.empty() && cur != ".") {
                stack.push_back(cur);
            }
            cur.clear();
        };
        for (char c : path) {
            if (c == '/') flush();
            else cur += c;
        }
        flush();
        string res;
        for (string& s : stack) res += "/" + s;
        if (res.empty()) res = "/";
        return res;
    }
};
