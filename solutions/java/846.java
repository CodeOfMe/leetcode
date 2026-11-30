// 846. A Hand of Straights
import java.util.*;
class Solution {
    // 贪心：排序后，每次以剩余最小牌为基数 base，尝试各扣掉一张 base..base+W-1。
    // 用多重集（值->剩余张数）实现，按升序处理每个仍有剩余的值。
    public boolean isNStraightHand(int[] hand, int W) {
        if (hand.length % W != 0) return false;
        TreeMap<Integer, Integer> cnt = new TreeMap<>();
        for (int v : hand) cnt.merge(v, 1, Integer::sum);
        for (Map.Entry<Integer, Integer> e : cnt.entrySet()) {
            int c = e.getValue();
            if (c == 0) continue;
            int base = e.getKey();
            for (int k = 0; k < W; k++) {
                Integer have = cnt.getOrDefault(base + k, 0);
                if (have < c) return false;
                cnt.put(base + k, have - c);
            }
        }
        return true;
    }
}
