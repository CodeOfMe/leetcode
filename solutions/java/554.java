// 554. Brick Wall
import java.util.*;
class Solution {
    // 统计每行砖块边界点（不含墙末尾）出现次数，穿过边界最多的竖线即最少穿砖数
    // 结果 = 墙高 m - 最大边界点数
    public int leastBricks(List<List<Integer>> wall) {
        Map<Integer, Integer> cnt = new HashMap<>();
        int m = wall.size();
        int mx = 0;
        for (List<Integer> row : wall) {
            int x = 0;
            // 每行去掉末尾边界（墙末尾不算内部边界点）
            for (int j = 0; j + 1 < row.size(); j++) {
                x += row.get(j);
                int c = cnt.getOrDefault(x, 0) + 1;
                cnt.put(x, c);
                mx = Math.max(mx, c);
            }
        }
        return m - mx; // 总高度减去最大边界点数
    }
}
