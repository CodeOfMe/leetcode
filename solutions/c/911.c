// 911. Online Election
#include "common.h"

// 预先算出每个投票时刻的胜者，查询时用二分定位时刻
typedef struct {
    int* winners;
    int* times;
    int n;
} TopVotedCandidate;

TopVotedCandidate* topVotedCandidateCreate(int* persons, int personsSize, int* times, int timesSize) {
    TopVotedCandidate* obj = (TopVotedCandidate*)malloc(sizeof(TopVotedCandidate));
    obj->n = timesSize;
    obj->winners = (int*)malloc(sizeof(int) * timesSize);
    obj->times = times;
    // 计数最多 N，用数组代替哈希表
    int* votes = (int*)calloc(personsSize + 1, sizeof(int));
    int winner = 0;
    for (int i = 0; i < timesSize; i++) {
        int p = persons[i];
        votes[p] += 1;
        if (votes[p] >= votes[winner]) winner = p;
        obj->winners[i] = winner;
    }
    free(votes);
    return obj;
}

int topVotedCandidateQ(TopVotedCandidate* obj, int t) {
    // 等价于 bisect.bisect(times, t) - 1
    int lo = 0, hi = obj->n;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (obj->times[mid] <= t) lo = mid + 1;
        else hi = mid;
    }
    int idx = lo - 1;
    return obj->winners[idx];
}

void topVotedCandidateFree(TopVotedCandidate* obj) {
    free(obj->winners);
    free(obj);
}
