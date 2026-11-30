// 822. Card Flipping Game
#include "common.h"

class Solution {
public:
    // 候选 = 正反面所有数字的并集，减去那些同一张牌正反相同的数字（它们一定会被选中）。
    // 取候选中的最小值，没有则返回 0。
    int flipGame(vector<int>& fronts, vector<int>& backs) {
        unordered_set<int> same;
        for (int i = 0; i < (int)fronts.size(); i++) {
            if (fronts[i] == backs[i]) same.insert(fronts[i]);
        }
        int best = 1001;
        for (int i = 0; i < (int)fronts.size(); i++) {
            if (!same.count(fronts[i])) best = min(best, fronts[i]);
            if (!same.count(backs[i])) best = min(best, backs[i]);
        }
        return best == 1001 ? 0 : best;
    }
};
