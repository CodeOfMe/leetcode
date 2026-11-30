// 997. Find the Town Judge
#include "common.h"
class Solution {
public:
    int findJudge(int N, vector<vector<int>>& trust) {
        // 法官：出度 0 且入度 N-1。用度统计等价 Python Counter(most_common)。
        vector<int> indeg(N + 1, 0), outdeg(N + 1, 0);
        for (auto& t : trust) {
            outdeg[t[0]]++;
            indeg[t[1]]++;
        }
        for (int j = 1; j <= N; j++)
            if (outdeg[j] == 0 && indeg[j] == N - 1) return j;
        return -1;
    }
};
