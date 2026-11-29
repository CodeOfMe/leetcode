// 638. Shopping Offers
#include "common.h"

class Solution {
public:
    // 深度优先搜索：cur 为当前已花费，needs 为剩余需求
    int dfs(vector<int>& price, vector<vector<int>>& special, int cur, vector<int>& needs) {
        // 不使用任何优惠券的直接购买成本
        int val = cur;
        for (int i = 0; i < (int)needs.size(); i++) val += price[i] * needs[i];

        // 遍历所有优惠券组合
        for (auto& s : special) {
            // 检查每种商品数量都不小于优惠券中要求的数量
            bool ok = true;
            for (int i = 0; i < (int)needs.size(); i++)
                if (needs[i] < s[i]) { ok = false; break; }
            if (!ok) continue;
            // 使用优惠券后的新需求
            vector<int> nxt(needs.size());
            for (int i = 0; i < (int)needs.size(); i++) nxt[i] = needs[i] - s[i];
            val = std::min(val, dfs(price, special, cur + s.back(), nxt));
        }
        return val;
    }

    int shoppingOffers(vector<int>& price, vector<vector<int>>& special, vector<int>& needs) {
        return dfs(price, special, 0, needs);
    }
};
