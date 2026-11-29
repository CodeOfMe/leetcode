// 1071. Greatest Common Divisor of Strings
#include "common.h"
class Solution {
public:
    // 寻找两个字符串最大公约数的函数（忠实还原 Python 的递归逻辑）
    string gcdOfStrings(string str1, string str2) {
        if (str1.size() == str2.size()) {
            // 长度相同：返回两者中相等的那个或空字符串
            return str1 == str2 ? str1 : "";
        }
        // 若 str1 比 str2 长，交换两者位置以便处理
        if (str1.size() > str2.size()) swap(str1, str2);

        // 检查前缀是否匹配，递归处理剩余部分；不匹配返回空字符串
        if (str1.substr(0, str2.size()) == str2)
            return gcdOfStrings(str1.substr(str2.size()), str2);
        return "";
    }
};
