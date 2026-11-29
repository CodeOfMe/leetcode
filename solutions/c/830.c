// 830. Positions of Large Groups
#include "common.h"

int** largeGroupPositions(char* s, int* returnSize, int** returnColumnSizes) {
    int n = (int)strlen(s);
    int** res = (int**)malloc(sizeof(int*) * (n > 0 ? n : 1));
    int* rc = (int*)malloc(sizeof(int) * (n > 0 ? n : 1));
    int cnt = 0, l = 0, r = 0;
    for (int i = 1; i < n; i++) {
        if (s[i] == s[i - 1]) {
            r += 1;
        } else if (r - l >= 2) {  // 此处 s[i] != s[i-1] 必然成立
            res[cnt] = (int*)malloc(sizeof(int) * 2);
            res[cnt][0] = l; res[cnt][1] = r; rc[cnt] = 2; cnt++;
        }
        if (s[i] != s[i - 1]) { l = r = i; }  // 重置左右指针
    }
    *returnSize = cnt;
    *returnColumnSizes = rc;
    return res;
}
