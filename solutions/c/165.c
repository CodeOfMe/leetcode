// 165. Compare Version Numbers
#include "common.h"

// 定义辅助函数：解析字符串中的数字部分和剩余部分
// 返回剩余部分指针（NULL 表示无剩余），并通过 out 输出解析出的整数
static char* getNum(char* s, int* out) {
    if (!s || *s == '\0') { *out = 0; return NULL; }

    for (int i = 0; s[i] != '\0'; i++) {
        if (s[i] == '.') {
            // 找到小数点，返回剩余部分和解析出的整数
            s[i] = '\0';
            *out = atoi(s);
            return s + i + 1;
        }
    }
    // 如果没有找到小数点，则返回整个字符串转换后的整数
    *out = atoi(s);
    return NULL;
}

int compareVersion(char* version1, char* version2) {
    while (1) {
        // 解析 version1/version2，获取剩余部分和解析出的整数
        int n1, n2;
        char* r1 = getNum(version1, &n1);
        char* r2 = getNum(version2, &n2);
        // 是否解析到有效整数段（剩余为 NULL 但原串为空表示已结束）
        int has1 = version1 != NULL, has2 = version2 != NULL;

        // 如果两字符串均解析完毕且无数字部分，则返回 0
        if (!has1 && !has2) return 0;

        // 如果 version1 有非零数值且大于 version2 对应的数值或 version2 为空，返回 1
        if (has1 && n1 > 0 && (!has2 || n1 > n2)) return 1;

        // 如果 version2 有非零数值且大于 version1 对应的数值或 version1 为空，返回 -1
        if (has2 && n2 > 0 && (!has1 || n2 > n1)) return -1;

        version1 = r1;
        version2 = r2;
    }
}
