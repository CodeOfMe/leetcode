// 1125. The Smallest Sufficient Team
#include "common.h"

// dp[skill_set] = 达到该技能集所需的人员列表（对应 Python 的 dp 字典）。
// n <= 16，技能集状态数 <= 1<<16，用定长数组代替哈希表；每个状态的人员列表定长 m。
int* smallestSufficientTeam(char** req_skills, int req_skillsSize,
                            char*** people, int peopleSize, int* peopleColSize,
                            int* returnSize) {
    int n = req_skillsSize, m = peopleSize;
    int states = 1 << n;

    // 技能 -> 索引 映射：对每人技能线性匹配 req_skills（n 很小）
    char* key[16];
    for (int i = 0; i < n; i++) key[i] = req_skills[i];

    // present/len/people 三张表
    bool* present = (bool*)calloc(states, sizeof(bool));
    int* len = (int*)calloc(states, sizeof(int));
    int (*pep)[16] = (int(*)[16])malloc(sizeof(int[16]) * states);
    present[0] = true; len[0] = 0;

    int* keys = (int*)malloc(sizeof(int) * states); // 快照当前 dp 的键

    for (int i = 0; i < m; i++) {
        int his = 0; // 当前人的技能状态
        for (int c = 0; c < peopleColSize[i]; c++) {
            for (int k = 0; k < n; k++)
                if (strcmp(people[i][c], key[k]) == 0) { his |= 1 << k; break; }  // people[i] 是 char**
        }
        // list(dp.items()) 的快照：先收集当前所有 present 状态
        int kc = 0;
        for (int s = 0; s < states; s++) if (present[s]) keys[kc++] = s;

        for (int t = 0; t < kc; t++) {
            int skill_set = keys[t];
            int with_him = skill_set | his;
            if (with_him == skill_set) continue;
            if (!present[with_him] || len[with_him] > len[skill_set] + 1) {
                present[with_him] = true;
                len[with_him] = len[skill_set] + 1;
                for (int p = 0; p < len[skill_set]; p++) pep[with_him][p] = pep[skill_set][p];
                pep[with_him][len[skill_set]] = i;
            }
        }
    }

    int full = states - 1;
    int* res = (int*)malloc(sizeof(int) * (len[full] > 0 ? len[full] : 1));
    for (int p = 0; p < len[full]; p++) res[p] = pep[full][p];
    *returnSize = len[full];

    free(present); free(len); free(pep); free(keys);
    return res;
}
