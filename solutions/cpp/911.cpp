// 911. Online Election
#include "common.h"

class TopVotedCandidate {
public:
    // 预先算出每个投票时刻的胜者，查询时用二分定位时刻
    vector<int> winners;
    vector<int> times;

    TopVotedCandidate(vector<int>& persons, vector<int>& _times) {
        times = _times;
        unordered_map<int, int> votes;
        int winner = 0;
        for (int i = 0; i < (int)persons.size(); i++) {
            int p = persons[i];
            winner = (++votes[p] >= votes[winner]) ? p : winner;
            winners.push_back(winner);
        }
    }

    int q(int t) {
        // 等价于 bisect.bisect(times, t) - 1
        auto it = upper_bound(times.begin(), times.end(), t);
        int idx = (int)(it - times.begin()) - 1;
        return winners[idx];
    }
};
