// 947. Most Stones Removed with Same Row or Column
import java.util.*;
class Solution {
    // 移除石子问题：DFS 统计独立岛数量，答案 = 石子数 - 岛数。
    // points 存所有点；rows/cols 是行、列索引。从每个仍在 points 的点起 DFS，
    // 沿同行/同列且仍在 points 的点递归，并移除访问过的点。
    private Set<Long> points;
    private Map<Integer, List<Integer>> rows, cols;

    private void dfs(int i, int j) {
        points.remove(((long) i << 32) | (j & 0xffffffffL));
        for (int y : rows.getOrDefault(i, Collections.emptyList())) {
            if (points.contains(((long) i << 32) | (y & 0xffffffffL))) dfs(i, y);
        }
        for (int x : cols.getOrDefault(j, Collections.emptyList())) {
            if (points.contains(((long) x << 32) | (j & 0xffffffffL))) dfs(x, j);
        }
    }

    public int removeStones(int[][] stones) {
        points = new HashSet<>();
        rows = new HashMap<>();
        cols = new HashMap<>();
        for (int[] s : stones) {
            points.add(((long) s[0] << 32) | (s[1] & 0xffffffffL));
            rows.computeIfAbsent(s[0], k -> new ArrayList<>()).add(s[1]);
            cols.computeIfAbsent(s[1], k -> new ArrayList<>()).add(s[0]);
        }
        int island = 0;
        for (int[] s : stones) {
            if (points.contains(((long) s[0] << 32) | (s[1] & 0xffffffffL))) {
                dfs(s[0], s[1]);
                island++;
            }
        }
        return stones.length - island;
    }
}
