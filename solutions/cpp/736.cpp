// 736. Parse Lisp Expression
#include "common.h"
class Solution {
public:
    // 判断 s 去掉前导 '-' 后是否为纯数字（对应 Python 的 item.lstrip("-").isdigit()）
    static bool isNumberStr(const string& s) {
        size_t k = 0;
        while (k < s.size() && s[k] == '-') k++;
        if (k == s.size()) return false;
        for (size_t p = k; p < s.size(); p++) {
            if (!isdigit((unsigned char)s[p])) return false;
        }
        return true;
    }

    int evaluate(string expression) {
        // scopes 作用域栈，items 表达式项栈，根节点默认 "root"
        vector<unordered_map<string, string>> scopes(1);
        vector<vector<string>> items(1, vector<string>{"root"});

        // 预处理：把 ')' 前后用空格隔开，再按空白切分
        string spaced;
        for (char c : expression) {
            if (c == ')') { spaced += " )"; }
            else spaced += c;
        }
        // 按空白手工切分，避免依赖 <sstream>
        vector<string> tokens;
        string cur;
        for (char c : spaced) {
            if (c == ' ') {
                if (!cur.empty()) { tokens.push_back(cur); cur.clear(); }
            } else {
                cur += c;
            }
        }
        if (!cur.empty()) tokens.push_back(cur);

        for (string item : tokens) {
            if (!item.empty() && item[0] == '(') {
                // 新的表达式块
                string op = item.substr(1);
                items.push_back(vector<string>{op});
                if (op == "let") {
                    scopes.push_back(scopes.back());  // let 复制当前作用域
                }
                continue;
            } else if (item == ")") {
                // 结束一个表达式块并求值
                if (items.back()[0] == "add") {
                    item = to_string(stoi(items.back()[1]) + stoi(items.back().back()));
                } else if (items.back()[0] == "mult") {
                    item = to_string(stoi(items.back()[1]) * stoi(items.back().back()));
                } else {
                    item = items.back().back();
                    auto it = scopes.back().find(item);
                    if (it != scopes.back().end()) item = it->second;
                    scopes.pop_back();
                }
                items.pop_back();
            }

            // 变量在作用域中且（非 let 或处于取值位置）则替换为值
            auto it = scopes.back().find(item);
            if (it != scopes.back().end() &&
                (items.back()[0] != "let" || items.back().size() % 2 == 0)) {
                item = it->second;
            }

            // let 表达式：把变量名与数值绑定到当前作用域
            if (items.back()[0] == "let" && isNumberStr(item)) {
                scopes.back()[items.back().back()] = item;
            }

            items.back().push_back(item);
        }

        return stoi(items.back().back());
    }
};
