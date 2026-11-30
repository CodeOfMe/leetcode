// 880. Decoded String at Index
#include "common.h"

// 解码字符串 S 中的第 K 个字符。
// 维护编码串前缀解码后的总长度 l，一旦 l >= K 就回溯：
// 先弹出末尾的数字（把 l 除回去），再 K %= l 定位到当前段内的位置；
// 若 K 归零则栈顶字母即答案，否则弹掉该字母并把 l 减 1。
char* decodeAtIndex(char* S, int K) {
    long long l = 0, k = K;
    int n = (int)strlen(S);
    char* stack = (char*)malloc(n);
    int top = 0;
    for (int i = 0; i < n; i++) {
        char c = S[i];
        if (c >= '0' && c <= '9') l = l * (c - '0'); // 数字：扩展当前总长度
        else l += 1;                                  // 字母：长度加 1
        stack[top++] = c;
        while (l >= k) {
            // 弹出末尾的数字，把长度除回去
            while (top > 0 && stack[top - 1] >= '0' && stack[top - 1] <= '9') {
                l /= (stack[--top] - '0');
            }
            k %= l;
            if (k == 0) { // 找到解码结果，栈顶即字母
                char* res = (char*)malloc(2);
                res[0] = stack[top - 1];
                res[1] = '\0';
                free(stack);
                return res;
            }
            l -= 1;
            top--; // 弹掉该字母
        }
    }
    char* res = (char*)malloc(2);
    res[0] = '\0';
    return res;
}
