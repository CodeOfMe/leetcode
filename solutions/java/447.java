// 447. Number of Boomerangs
import java.util.*;
class Solution {
    // 对每个点统计到其它点的距离频次，相同距离 c 个贡献 c*(c-1)
    public int numberOfBoomerangs(int[][] points) {
        int res = 0;
        for (int[] p : points) {
            Map<Integer, Integer> dic = new HashMap<>();
            for (int[] q : points) {
                int dx = p[0] - q[0], dy = p[1] - q[1];
                dic.merge(dx * dx + dy * dy, 1, Integer::sum);
            }
            for (int c : dic.values()) res += c * (c - 1);
        }
        return res;
    }
}
