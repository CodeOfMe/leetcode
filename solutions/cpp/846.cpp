// 846. A Hand of Straights
#include "common.h"
class Solution {
public:
    // 贪心：排序后，每次以剩余最小牌为基数 base，尝试各扣掉一张 base..base+W-1。
    // 用多重集（值->剩余张数）实现，按升序处理每个仍有剩余的值。
    bool isNStraightHand(vector<int>& hand, int W) {
        if ((int)hand.size() % W != 0) return false;
        map<int, int> cnt;
        for (int v : hand) cnt[v]++;
        for (auto it = cnt.begin(); it != cnt.end(); ++it) {
            int c = it->second;
            if (c == 0) continue;
            int base = it->first;
            for (int k = 0; k < W; k++) {
                auto jt = cnt.find(base + k);
                if (jt == cnt.end() || jt->second < c) return false;
                jt->second -= c;
            }
        }
        return true;
    }
};
