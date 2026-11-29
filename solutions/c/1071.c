// 1071. Greatest Common Divisor of Strings
#include "common.h"

// 寻找两个字符串最大公约数的函数（忠实还原 Python 的递归逻辑）
char* gcdOfStrings(char* str1, char* str2) {
    int l1 = (int)strlen(str1), l2 = (int)strlen(str2);
    if (l1 == l2) {
        // 长度相同：返回两者中相等的那个或空字符串
        return strcmp(str1, str2) == 0 ? strdup(str1) : strdup("");
    }

    // 若 str1 比 str2 长，交换两者位置以便处理
    if (l1 > l2) {
        char* tmp = str1; str1 = str2; str2 = tmp;
        int t = l1; l1 = l2; l2 = t;
    }

    // 检查前缀是否匹配：str1 的前 l2 个字符是否等于 str2
    if (strncmp(str1, str2, l2) == 0) {
        // 递归处理剩余部分 str1[l2:]
        return gcdOfStrings(str1 + l2, str2);
    }
    // 不匹配返回空字符串
    return strdup("");
}
