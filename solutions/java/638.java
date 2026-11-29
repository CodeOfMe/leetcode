// 638. Shopping Offers
import java.util.*;

class Solution {
    // 深度优先搜索：cur 为当前已花费，needs 为剩余需求
    private int dfs(List<Integer> price, List<List<Integer>> special, int cur, List<Integer> needs) {
        // 不使用任何优惠券的直接购买成本
        int val = cur;
        for (int i = 0; i < needs.size(); i++) val += price.get(i) * needs.get(i);

        // 遍历所有优惠券组合
        for (List<Integer> s : special) {
            // 检查每种商品数量都不小于优惠券中要求的数量
            boolean ok = true;
            for (int i = 0; i < needs.size(); i++)
                if (needs.get(i) < s.get(i)) { ok = false; break; }
            if (!ok) continue;
            // 使用优惠券后的新需求
            List<Integer> nxt = new ArrayList<>();
            for (int i = 0; i < needs.size(); i++) nxt.add(needs.get(i) - s.get(i));
            val = Math.min(val, dfs(price, special, cur + s.get(s.size() - 1), nxt));
        }
        return val;
    }

    public int shoppingOffers(List<Integer> price, List<List<Integer>> special, List<Integer> needs) {
        return dfs(price, special, 0, needs);
    }
}
