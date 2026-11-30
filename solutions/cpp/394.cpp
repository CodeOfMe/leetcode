// 394. Decode String
#include "common.h"
class Solution {
public:
    // 解码字符串的实现。使用栈来帮助处理嵌套的括号结构。
    string decodeString(string s) {
        vector<pair<string, int>> stack; // 存 (string, num) 对，对应 Python 的压栈顺序
        int num = 0;
        string str;
        for (char c : s) {
            // 遇到左括号时，将当前累积的数和字符串压入栈中，并重置它们
            if (c == '[') {
                stack.push_back({str, num});
                num = 0;
                str = "";
            }
            // 遇到右括号时，从栈中弹出上一个数和字符串，并更新当前的解码结果
            else if (c == ']') {
                auto [pre_string, pre_num] = stack.back();
                stack.pop_back();
                string cur = str;
                str = pre_string;
                for (int r = 0; r < pre_num; r++) str += cur;
            }
            // 当前字符是数字时，构建数字
            else if (isdigit(c)) {
                num = num * 10 + (c - '0');
            }
            // 其他情况下直接拼接当前字符
            else {
                str += c;
            }
        }
        return str;
    }
};
