// 954. Array of Doubled Pairs
#include "common.h"
class Solution {
public:
    bool canReorderDoubled(vector<int>& A) {
        unordered_map<int, int> cnt;
        for (int x : A) cnt[x]++;
        vector<int> sorted = A;
        sort(sorted.begin(), sorted.end(), [](int x, int y) { return abs(x) < abs(y); });
        for (int a : sorted) {
            if (cnt[a] > 0 && cnt[a * 2] > 0) {           // 与 2a 配对
                cnt[a]--; cnt[a * 2]--;
            } else if (cnt[a] > 0 && a % 2 == 0 && cnt[a / 2] > 0) { // 与 a/2 配对
                cnt[a]--; cnt[a / 2]--;
            }
        }
        for (int a : A) if (cnt[a] != 0) return false;
        return true;
    }
};
