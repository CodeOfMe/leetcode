// 670. Maximum Swap
#include "common.h"

// 枚举所有 i<j 的交换机会，取能得到的最大数字
int maximumSwap(int num) {
    char buf[16];
    sprintf(buf, "%d", num);
    int len = (int)strlen(buf);
    int res = num;
    for (int i = 0; i < len - 1; i++) {
        for (int j = i + 1; j < len; j++) {
            if (buf[j] > buf[i]) {
                // 交换位置 i 与 j 上的数字后组成新数
                long long tmp = 0;
                for (int p = 0; p < len; p++) {
                    char c;
                    if (p == i) c = buf[j];
                    else if (p == j) c = buf[i];
                    else c = buf[p];
                    tmp = tmp * 10 + (c - '0');
                }
                if (tmp > res) res = (int)tmp;
            }
        }
    }
    return res;
}
