// 403. Frog Jump
import java.util.*;
class Solution {
    public boolean canCross(int[] stones) {
        // 记忆化搜索：dfs(unit,last) 表示当前在 unit、上次跳 last 步，能否跳到终点
        Set<Integer> stoneSet = new HashSet<>();
        for (int s : stones) stoneSet.add(s);
        if (!stoneSet.contains(1)) return false;
        int target = stones[stones.length - 1];
        Map<Long, Boolean> memo = new HashMap<>();
        return dfs(stoneSet, target, 1, 1, memo);
    }

    private boolean dfs(Set<Integer> stoneSet, int target, int unit, int last, Map<Long, Boolean> memo) {
        if (unit == target) return true;
        long key = ((long) unit << 20) | last;
        if (memo.containsKey(key)) return memo.get(key);
        boolean res = false;
        for (int d = -1; d <= 1 && !res; d++) {
            int move = last + d;
            if (move > 0 && stoneSet.contains(unit + move))
                res = dfs(stoneSet, target, unit + move, move, memo);
        }
        memo.put(key, res);
        return res;
    }
}
