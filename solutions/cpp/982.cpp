// 982. Triples with Bitwise AND Equal To Zero
#include "common.h"
class Solution {
public:
    int countTriplets(vector<int>& A) {
        // 统计所有 a & b 的结果出现次数
        unordered_map<int, int> cnt;
        for (int a : A) for (int b : A) cnt[a & b]++;
        // 对每个 a 与每个出现过的 k，若 a & k == 0 则累加计数
        long long ans = 0;
        for (int a : A) for (auto& p : cnt) if ((a & p.first) == 0) ans += p.second;
        return (int)ans;
    }
};
