// 948. Bag of Tokens
#include "common.h"

static int cmpInt(const void* a, const void* b) {
    int x = *(const int*)a, y = *(const int*)b;
    return (x > y) - (x < y);
}

int bagOfTokensScore(int* tokens, int tokensSize, int power) {
    qsort(tokens, tokensSize, sizeof(int), cmpInt); // 令牌升序排序
    int l = 0, r = tokensSize - 1, score = 0;       // 双指针与得分
    while (l <= r) {
        if (power >= tokens[l]) {   // 能打出最小令牌换分数
            power -= tokens[l++];
            score++;
        } else if (score > 0 && l != r) { // 否则用最大的令牌换回得分
            power += tokens[r--];
            score--;
        } else {
            break;
        }
    }
    return score;
}
