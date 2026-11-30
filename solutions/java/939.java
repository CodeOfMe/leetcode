// 939. Minimum Area Rectangle
import java.util.*;
class Solution {
    public int minAreaRect(int[][] points) {
        // seen: base(y) -> (y -> 上一次出现的横坐标 x)
        Map<Integer, Map<Integer, Integer>> seen = new HashMap<>();
        int[][] pts = points.clone();
        Arrays.sort(pts, (a, b) -> a[0] != b[0] ? a[0] - b[0] : a[1] - b[1]);
        long res = -1;            // -1 表示尚未找到（等价 inf）
        int baseX = -1;
        List<Integer> bases = new ArrayList<>();
        for (int[] p : pts) {
            int x = p[0], y = p[1];
            if (x != baseX) { baseX = x; bases.clear(); }
            for (int base : bases) {
                Map<Integer, Integer> m = seen.computeIfAbsent(base, k -> new HashMap<>());
                if (m.containsKey(y)) {
                    long area = (long)(x - m.get(y)) * (y - base);
                    if (res < 0 || area < res) res = area;
                }
                m.put(y, x);
            }
            bases.add(y);
        }
        return res < 0 ? 0 : (int)res;
    }
}
