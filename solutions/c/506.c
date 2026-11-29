// 506. Relative Ranks
#include "common.h"

// 按分数从大到小排序，前 3 名为奖牌，其余为名次字符串；再按原顺序输出。
// 忠实还原 Python 的 rank 字典做法。
typedef struct { int val; int idx; } Pair;

static int cmp_pair_desc(const void* a, const void* b) {
    const Pair* pa = (const Pair*)a;
    const Pair* pb = (const Pair*)b;
    return pb->val - pa->val;
}

char** findRelativeRanks(int* score, int scoreSize, int* returnSize) {
    char** res = (char**)malloc(sizeof(char*) * (scoreSize > 0 ? scoreSize : 1));
    Pair* pairs = (Pair*)malloc(sizeof(Pair) * (scoreSize > 0 ? scoreSize : 1));
    for (int i = 0; i < scoreSize; i++) { pairs[i].val = score[i]; pairs[i].idx = i; }
    qsort(pairs, scoreSize, sizeof(Pair), cmp_pair_desc);

    for (int i = 0; i < scoreSize; i++) {
        int idx = pairs[i].idx;
        res[idx] = (char*)malloc(32);
        if (i == 0) strcpy(res[idx], "Gold Medal");
        else if (i == 1) strcpy(res[idx], "Silver Medal");
        else if (i == 2) strcpy(res[idx], "Bronze Medal");
        else sprintf(res[idx], "%d", i + 1);
    }
    free(pairs);
    *returnSize = scoreSize;
    return res;
}
