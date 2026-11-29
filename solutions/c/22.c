// 22. Generate Parentheses
#include "common.h"

// 逐层展开：每个状态 (左括号数 l, 右括号数 r, 当前串 s)，
// 每步能加左括号(l+1<=n)或加右括号(l>r)。忠实还原 Python 的 BFS。
char** generateParenthesis(int n, int* returnSize) {
    int cap = 1 << (2 * n + 2);
    int* l = (int*)malloc(sizeof(int) * cap);
    int* r = (int*)malloc(sizeof(int) * cap);
    char** s = (char**)malloc(sizeof(char*) * cap);
    int cnt = 1;
    l[0] = 0; r[0] = 0; s[0] = strdup("");

    for (int step = 0; step < 2 * n; step++) {
        int* nl = (int*)malloc(sizeof(int) * cap);
        int* nr = (int*)malloc(sizeof(int) * cap);
        char** ns = (char**)malloc(sizeof(char*) * cap);
        int nc = 0;
        for (int i = 0; i < cnt; i++) {
            if (l[i] + 1 <= n) {  // 加左括号
                nl[nc] = l[i] + 1; nr[nc] = r[i];
                char* t = (char*)malloc(strlen(s[i]) + 2);
                strcpy(t, s[i]); strcat(t, "(");
                ns[nc++] = t;
            }
            if (l[i] - r[i]) {    // 加右括号
                nl[nc] = l[i]; nr[nc] = r[i] + 1;
                char* t = (char*)malloc(strlen(s[i]) + 2);
                strcpy(t, s[i]); strcat(t, ")");
                ns[nc++] = t;
            }
            free(s[i]);
        }
        free(l); free(r); free(s);
        l = nl; r = nr; s = ns; cnt = nc;
    }
    (void)r;
    *returnSize = cnt;
    return s;
}
