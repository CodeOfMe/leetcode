// 205. Isomorphic Strings
#include "common.h"

class Solution {
public:
    // 判断两个字符串是否同构（双向一一对应）
    bool isIsomorphic(string s, string t) {
        // 判断两个字符串长度是否相等
        if (s.size() != t.size()) return false;

        // 用两张映射表对应 Python 的字典 dic 与其 values
        vector<int> s2t(256, -1), t2s(256, -1);

        for (int i = 0; i < (int)s.size(); i++) {
            unsigned char a = (unsigned char)s[i];
            unsigned char b = (unsigned char)t[i];
            if (s2t[a] == -1 && t2s[b] == -1) {
                // 当前字符没有映射且目标字符未被使用，建立对应关系
                s2t[a] = b;
                t2s[b] = a;
            } else if (s2t[a] != (int)b) {
                // 已有映射但不匹配，返回 false
                return false;
            }
        }

        return true; // 完成遍历，返回 true
    }
};
