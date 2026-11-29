// 1042. Flower Planting With No Adjacent
import java.util.*;

class Solution {
    // 邻接表 + 贪心，每个花园取 1..4 中最小未被相邻占用的颜色
    public int[] gardenNoAdj(int N, int[][] paths) {
        int[] res = new int[N];
        List<List<Integer>> G = new ArrayList<>();
        for (int i = 0; i < N; i++) G.add(new ArrayList<>());
        for (int[] p : paths) {
            G.get(p[0] - 1).add(p[1] - 1);
            G.get(p[1] - 1).add(p[0] - 1);
        }
        for (int i = 0; i < N; i++) {
            Set<Integer> used = new HashSet<>();
            for (int j : G.get(i)) used.add(res[j]);
            for (int c = 1; c <= 4; c++)
                if (!used.contains(c)) { res[i] = c; break; }
        }
        return res;
    }
}
