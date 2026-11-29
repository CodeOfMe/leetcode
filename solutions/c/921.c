// 921. Minimum Add to Make Parentheses Valid
#include "common.h"

// r 记录需要添加的右括号数量，l 计数未匹配的左括号
int minAddToMakeValid(char* s) {
    int r = 0, l = 0;
    for (int i = 0; s[i]; i++) {
        if (s[i] == '(') {
            l++;                       // 遇到左括号入栈
        } else if (l > 0) {            // 栈不空可匹配一个左括号
            l--;
        } else {
            r++;                       // 栈空遇右括号需补一个
        }
    }
    return r + l;                       // 需补的左括号 + 右括号总数
}
