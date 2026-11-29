// 1249. Minimum Remove to Make Valid Parentheses
#include "common.h"

// 两遍扫描：第一遍正序丢弃多余的右括号，第二遍（对已反转串）丢弃多余的左括号。
// 每遍结束后把结果反转作为下一遍的输入，故第二遍结束时 buf 恰好恢复正序。
char* minRemoveToMakeValid(char* s) {
    int len = (int)strlen(s);
    char* buf = (char*)malloc(len + 1);   // 当前待处理串 s
    char* res = (char*)malloc(len + 1);   // 当前遍的累积结果
    strcpy(buf, s);

    char l = '(', r = ')';
    for (int pass = 0; pass < 2; pass++) {
        int b = 0, w = 0;
        for (int i = 0; i < len; i++) {
            char c = buf[i];
            if (c == r && b <= 0) continue;   // 右括号且无剩余左括号，跳过
            if (c == l) b++;
            if (c == r) b--;
            res[w++] = c;
        }
        res[w] = '\0';
        // 下一遍的输入 s = res 反转；交换括号方向、重置计数
        for (int i = 0; i < w; i++) buf[i] = res[w - 1 - i];
        buf[w] = '\0';
        len = w;
        char tmp = l; l = r; r = tmp;
    }
    free(res);
    return buf;   // 第二遍反转后恰为正序有效串
}
