// 781. Rabbits in Forest
#include "common.h"

// 统计每种回答 ans 当前已计数的人数 dic[ans]。
// 若 ans 没出现过，或当前组已计数人数 > ans（说明该组最多 ans+1 人装不下），
// 则新开一组，结果加上 ans+1；否则当前组计数加一。
int numRabbits(int* answers, int answersSize) {
    int dic[1000];
    memset(dic, 0, sizeof(dic));
    int res = 0;
    for (int i = 0; i < answersSize; i++) {
        int ans = answers[i];
        if (dic[ans] == 0 || dic[ans] > ans) {
            dic[ans] = 1;
            res += ans + 1;
        } else {
            dic[ans] += 1;
        }
    }
    return res;
}
