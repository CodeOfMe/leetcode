// 718. Maximum Length of Repeated Subarray
#include "common.h"

// 忠实还原 Python 的字符串匹配思路：把 A 用分隔符 X 包裹成 "X a X a ... X"，
// 逐步把 B 的元素拼进 sub，若 sub 是 A 的子串则匹配长度加一，否则去掉最旧的一个元素。
int findLength(int* A, int ASize, int* B, int BSize) {
    // 构造 A 的字符串形式，预留足够空间（每个元素最多几位 + 一个 X）
    char *sa = (char *)malloc((size_t)ASize * 12 + 4);
    int p = 0;
    sa[p++] = 'X';
    for (int i = 0; i < ASize; i++) p += sprintf(sa + p, "%dX", A[i]);
    sa[p] = '\0';

    char *sub = (char *)malloc((size_t)BSize * 12 + 4);
    sub[0] = 'X'; sub[1] = '\0';
    int sublen = 1;
    int res = 0;

    for (int i = 0; i < BSize; i++) {
        sublen += sprintf(sub + sublen, "%dX", B[i]);
        if (strstr(sa, sub) != NULL) {
            res += 1;
        } else {
            // 去掉最旧的一个元素：sub[1:] 中第一个 X 的位置 + 1，等价于从该 X 处截取
            char *q = strchr(sub + 1, 'X');
            memmove(sub, q, strlen(q) + 1);
        }
    }

    free(sa);
    free(sub);
    return res;
}
