// 763. Partition Labels
#include "common.h"

// 忠实还原 Python 思路：每次找最小的 i，使前缀 S[:i] 的字符集与剩余 S[i:] 的字符集无交集，
// 该 i 即为一个分割片段的大小。
int* partitionLabels(char* S, int* returnSize) {
    int n = (int)strlen(S);
    int* sizes = (int*)malloc(sizeof(int) * n);
    *returnSize = 0;

    int start = 0;
    while (start < n) {
        int i = 1;
        // 计算前缀 S[start:start+i] 与剩余 S[start+i:] 的字符集是否有交集
        while (1) {
            bool seen[26] = {0};
            bool overlap = false;
            for (int k = start; k < start + i; k++) seen[S[k] - 'a'] = true;
            for (int k = start + i; k < n; k++) {
                if (seen[S[k] - 'a']) { overlap = true; break; }
            }
            if (!overlap) break;
            i++;
        }
        sizes[(*returnSize)++] = i;
        start += i;
    }
    return sizes;
}
