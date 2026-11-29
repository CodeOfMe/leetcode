// 20. Valid Parentheses
#include "common.h"

// 用栈：左括号入栈，右括号检查栈顶是否匹配（忠实还原 Python）
bool isValid(char* s) {
    char* stack = (char*)malloc(strlen(s) + 1);
    int top = 0;
    const char* lefts = "([{";
    const char* rights = ")]}";
    for (int i = 0; s[i]; i++) {
        char c = s[i];
        int li = -1, ri = -1;
        for (int k = 0; k < 3; k++) {
            if (lefts[k] == c) li = k;
            if (rights[k] == c) ri = k;
        }
        if (li >= 0) stack[top++] = c;
        else {
            if (top == 0) { free(stack); return false; }
            char popped = stack[--top];
            int pl = -1;
            for (int k = 0; k < 3; k++) if (lefts[k] == popped) pl = k;
            if (pl != ri) { free(stack); return false; }
        }
    }
    bool ans = (top == 0);
    free(stack);
    return ans;
}
