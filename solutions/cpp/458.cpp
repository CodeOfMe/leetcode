// 458. Poor Pigs
#include "common.h"

class Solution {
public:
    // 每只猪有 (minutesToTest / minutesToDie + 1) 种状态，
    // pigs 只猪能编码 states^pigs 个桶，找到最小的 pigs 使其 >= buckets。
    int poorPigs(int buckets, int minutesToDie, int minutesToTest) {
        int states = minutesToTest / minutesToDie + 1;
        int pigs = 0;
        long long cover = 1;  // states^pigs
        while (cover < buckets) {
            cover *= states;
            pigs++;
        }
        return pigs;
    }
};
