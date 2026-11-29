// 1021. Remove Outermost Parentheses
#include "common.h"

// 逐字符扫描，左右括号数相等时得到一个原子，去掉其最外层括号。
char* removeOuterParentheses(char* S) {
    int l = 0, r = 0;
    int len = (int)strlen(S);
    char* res = (char*)malloc(sizeof(char) * (len + 1));
    int rc = 0;          // 结果长度
    int cur_start = 0;   // 当前子串起点
    for (int i = 0; i < len; i++) {
        char s = S[i];
        if (s == '(') l += 1;
        else if (s == ')') r += 1;
        if (l == r) {
            // 原子为 S[cur_start..i]，去掉首尾 append S[cur_start+1 .. i-1]
            for (int k = cur_start + 1; k <= i - 1; k++) res[rc++] = S[k];
            cur_start = i + 1;
        }
    }
    res[rc] = '\0';
    return res;
}
