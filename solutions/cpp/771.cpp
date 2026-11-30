// 771. Jewels and Stones
#include "common.h"
class Solution {
public:
    int numJewelsInStones(string jewels, string stones) {
        unordered_set<char> sj(jewels.begin(), jewels.end());
        int cnt = 0;
        for (char s : stones) if (sj.count(s)) cnt++;
        return cnt;
    }
};
