// 997. Find the Town Judge
#include "common.h"

// 法官：不信任任何人（出度 0）且被 N-1 个人信任（入度 N-1）。
// 用出度/入度统计，与 Python 的 Counter(most_common) 等价。
int findJudge(int N, int** trust, int trustSize, int* trustColSize) {
    int* indeg = (int*)calloc(N + 1, sizeof(int));
    int* outdeg = (int*)calloc(N + 1, sizeof(int));
    for (int i = 0; i < trustSize; i++) {
        int a = trust[i][0], b = trust[i][1];
        outdeg[a] += 1;
        indeg[b] += 1;
    }
    int ans = -1;
    for (int j = 1; j <= N; j++) {
        if (outdeg[j] == 0 && indeg[j] == N - 1) { ans = j; break; }
    }
    free(indeg); free(outdeg);
    return ans;
}
