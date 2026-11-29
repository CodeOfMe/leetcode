// 678. Valid Parenthesis String
#include "common.h"

// 用两个栈分别记录左括号和星号的下标，最后用星号匹配剩余的左括号。
bool checkValidString(char* s) {
    int n = (int)strlen(s);
    int* left = (int*)malloc(sizeof(int) * n);        // 左括号下标栈
    int* star = (int*)malloc(sizeof(int) * n);        // 星号下标栈
    int lt = 0, st = 0;
    for (int i = 0; i < n; i++) {
        if (s[i] == '(') {
            left[lt++] = i;
        } else if (s[i] == '*') {
            star[st++] = i;
        } else if (lt > 0) {        // 右括号优先匹配左括号
            lt--;
        } else if (st > 0) {        // 否则用星号替代左括号
            st--;
        } else {
            free(left); free(star);
            return false;
        }
    }
    // 用位于左括号之后的星号填补剩余左括号
    while (lt > 0 && st > 0 && left[lt - 1] < star[st - 1]) { lt--; st--; }
    free(left); free(star);
    return lt == 0;
}
