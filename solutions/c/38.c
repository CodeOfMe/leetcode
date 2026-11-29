// 38. Count and Say
#include "common.h"

char* countAndSay(int n) {
    // 初始字符串为 "1"，反复生成下一个序列
    char* curr = (char*)malloc(10000);
    curr[0] = '1'; curr[1] = '\0';
    int len = 1;
    for (int i = 0; i < n - 1; i++) {
        char* tmp = (char*)malloc(10000);
        int t = 0, cnt = 1;
        for (int j = 0; j < len; j++) {
            if (j > 0 && curr[j - 1] == curr[j]) {
                cnt += 1;
            } else if (j > 0) {
                t += sprintf(tmp + t, "%d%c", cnt, curr[j - 1]);
                cnt = 1;
            }
            if (j == len - 1) {
                t += sprintf(tmp + t, "%d%c", cnt, curr[j]);
            }
        }
        tmp[t] = '\0';
        free(curr);
        curr = tmp;
        len = t;
    }
    return curr;
}
