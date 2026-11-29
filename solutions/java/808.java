// 808. Soup Servings
import java.util.*;
class Solution {
    Map<Long, Double> visited;

    public double soupServings(int n) {
        // 当 N 很大时结果趋近于 1，直接返回
        if (n > 4800) return 1.0;
        visited = new HashMap<>();
        double ans = dfs(n, n);
        // 四舍五入保留 5 位小数
        return Math.round(ans * 1e5) / 1e5d;
    }

    private double dfs(int a, int b) {
        long key = (long) a * 1000000L + b;
        if (visited.containsKey(key)) return visited.get(key);
        if (a <= 0 || b <= 0) {
            // a 先空: 1.0；同时空: 0.5；b 先空: 0.0
            if (a < b) return 1.0;
            if (a == b) return 0.5;
            return 0.0;
        }
        double v = 0.25 * (dfs(a - 100, b) + dfs(a - 75, b - 25) + dfs(a - 50, b - 50) + dfs(a - 25, b - 75));
        visited.put(key, v);
        return v;
    }
}
