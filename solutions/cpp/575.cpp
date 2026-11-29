// 575. Distribute Candies
#include "common.h"

class Solution {
public:
    int distributeCandies(vector<int>& candyType) {
        // 计算唯一糖果种类数
        unordered_set<int> uniq(candyType.begin(), candyType.end());
        // 种类数不超过一半就全拿，否则最多只能拿一半
        int half = (int)candyType.size() / 2;
        return (int)uniq.size() <= half ? (int)uniq.size() : half;
    }
};
