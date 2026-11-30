// 822. Card Flipping Game
import java.util.*;
class Solution {
    // 候选 = 正反面所有数字的并集，减去同一张牌正反相同的数字。取最小值，没有则返回 0。
    public int flipGame(int[] fronts, int[] backs) {
        Set<Integer> same = new HashSet<>();
        for (int i = 0; i < fronts.length; i++) {
            if (fronts[i] == backs[i]) same.add(fronts[i]);
        }
        int best = 1001;
        for (int i = 0; i < fronts.length; i++) {
            if (!same.contains(fronts[i])) best = Math.min(best, fronts[i]);
            if (!same.contains(backs[i])) best = Math.min(best, backs[i]);
        }
        return best == 1001 ? 0 : best;
    }
}
