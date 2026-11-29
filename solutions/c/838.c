// 838. Push Dominoes
#include "common.h"

char* pushDominoes(char* s) {
    int n = (int)strlen(s);
    // l[i] = i 到右侧最近的 L 的距离（仅当中间无 R 阻隔），r[i] 类似到左侧最近 R
    int* l = (int*)malloc(sizeof(int) * (size_t)(n > 0 ? n : 1));
    int* r = (int*)malloc(sizeof(int) * (size_t)(n > 0 ? n : 1));
    for (int i = 0; i < n; i++) { l[i] = -1; r[i] = -1; }
    int pre_r = -1;  // 左侧最近 R 的位置
    for (int i = 0; i < n; i++) {
        if (s[i] == '.' && pre_r != -1) r[i] = i - pre_r;
        else if (s[i] == 'R') pre_r = i;
        else if (s[i] == 'L') pre_r = -1;
    }
    int pre_l = -1;  // 右侧最近 L 的位置
    for (int i = n - 1; i >= 0; i--) {
        if (s[i] == '.' && pre_l != -1) l[i] = pre_l - i;
        else if (s[i] == 'L') pre_l = i;
        else if (s[i] == 'R') pre_l = -1;
    }
    char* res = (char*)malloc((size_t)n + 1);
    for (int i = 0; i < n; i++) {
        if (s[i] == 'L' || s[i] == 'R') res[i] = s[i];
        else if (l[i] != -1 && r[i] != -1) {
            if (l[i] < r[i]) res[i] = 'L';
            else if (r[i] < l[i]) res[i] = 'R';
            else res[i] = '.';
        } else if (l[i] != -1) res[i] = 'L';
        else if (r[i] != -1) res[i] = 'R';
        else res[i] = '.';
    }
    res[n] = '\0';
    free(l); free(r);
    return res;
}
