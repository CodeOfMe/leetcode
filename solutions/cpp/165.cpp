// 165. Compare Version Numbers
#include "common.h"

class Solution {
public:
    // 解析字符串首段数字：返回 (剩余部分, 数字)。空或 None 用空 optional 表示。
    pair<optional<string>, optional<int>> getNum(optional<string> s) {
        if (!s.has_value() || s->empty()) return {nullopt, nullopt};
        const string& str = *s;
        for (int i = 0; i < (int)str.size(); i++) {
            if (str[i] == '.') {
                return {str.substr(i + 1), stoi(str.substr(0, i))};
            }
        }
        return {nullopt, stoi(str)};
    }

    int compareVersion(string version1, string version2) {
        optional<string> v1 = version1, v2 = version2;
        while (true) {
            auto r1 = getNum(v1);
            v1 = r1.first;
            optional<int> n1 = r1.second;
            auto r2 = getNum(v2);
            v2 = r2.first;
            optional<int> n2 = r2.second;

            // 两者均解析完毕且无数字，相等
            if (!v1.has_value() && !v2.has_value() && !n1.has_value() && !n2.has_value())
                return 0;

            // version1 有非零数值且更大，或 version2 为空
            if (n1.has_value() && *n1 > 0 && (!n2.has_value() || *n1 > *n2))
                return 1;

            // version2 有非零数值且更大，或 version1 为空
            if (n2.has_value() && *n2 > 0 && (!n1.has_value() || *n2 > *n1))
                return -1;
        }
    }
};
