// 70. Climbing Stairs
import java.util.*;
class Solution {
    Map<Integer, Integer> memo = new HashMap<>();
    int N;

    int dfs(int i) {
        if (i >= N) return i == N ? 1 : 0;
        if (!memo.containsKey(i)) memo.put(i, dfs(i + 1) + dfs(i + 2));
        return memo.get(i);
    }

    public int climbStairs(int n) {
        // 自顶向下记忆化搜索
        N = n;
        return dfs(0);
    }
}
