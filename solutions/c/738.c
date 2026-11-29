// 738. Monotone Increasing Digits
#include "common.h"

int monotoneIncreasingDigits(int N) {
    /*
     * 从右向左遍历数字每一位，一旦发现某位比前一位小，则将该位置及其右边调整，
     * 使数字单调递增：找到第一个不满足单调递增的位置，其左边保持（减 1），右边全部变 9。
     */
    char n[16];
    sprintf(n, "%d", N);
    int len = (int)strlen(n);
    int pos = 0;

    for (int i = 0; i < len; i++) {
        int cur = n[i] - '0';
        if (i > 0 && cur < (n[i - 1] - '0')) {
            // 当前位比前一位小，需要调整使其单调递增
            char out[16];
            int k = 0;
            for (int t = 0; t < pos; t++) out[k++] = n[t];
            if ((n[pos] - '0') > 1) {
                out[k++] = (char)('0' + (n[pos] - '0') - 1);
                for (int t = 0; t < len - 1 - pos; t++) out[k++] = '9';
            } else {
                for (int t = 0; t < len - 1 - pos; t++) out[k++] = '9';
            }
            out[k] = '\0';
            return atoi(out);
        } else if (i > 0 && n[i] != n[i - 1]) {
            // 记录第一个不满足单调递增（变化）的位置
            pos = i;
        }
    }
    return N;
}
