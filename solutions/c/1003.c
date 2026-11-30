// 1003. Check If Word Is Valid After Substitutions
#include "common.h"

// 判断字符串 S 是否由合法的 "abc" 子串组成（栈模拟）
bool isValid(char* S) {
    size_t n = strlen(S);
    char* stack = (char*)malloc(n + 1);
    int top = 0;
    for (size_t i = 0; i < n; i++) {
        char ch = S[i];
        if (ch == 'c') {
            // 检查栈顶两个元素是否为 'a' 和 'b'
            if (top < 2 || stack[top - 2] != 'a' || stack[top - 1] != 'b') {
                free(stack);
                return false;
            }
            top -= 2; // 弹出栈顶的 'b' 和 'a'
        } else {
            // 其他字符直接入栈
            stack[top++] = ch;
        }
    }
    bool ok = (top == 0); // 栈为空则表示所有合法子串匹配成功
    free(stack);
    return ok;
}
