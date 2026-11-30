// 1001. Grid Illumination
import java.util.*;

class Solution {
    public List<Integer> gridIllumination(int N, int[][] lamps, int[][] queries) {
        // 初始化灯的状态集合和方向计数器
        Set<Long> lampsOn = new HashSet<>();
        Map<Integer, Integer> rowsOn = new HashMap<>();
        Map<Integer, Integer> colsOn = new HashMap<>();
        Map<Integer, Integer> diagTLBR = new HashMap<>(); // 主对角线：c - r
        Map<Integer, Integer> diagBLTR = new HashMap<>(); // 副对角线：c + r - N

        // 将所有开启的灯的位置加入集合，并更新方向计数器
        for (int[] p : lamps) {
            int r = p[0], c = p[1];
            long key = ((long) r << 32) | (c & 0xffffffffL);
            if (lampsOn.contains(key)) continue; // 去重，避免重复计数
            lampsOn.add(key);
            rowsOn.merge(r, 1, Integer::sum);
            colsOn.merge(c, 1, Integer::sum);
            diagTLBR.merge(c - r, 1, Integer::sum);
            diagBLTR.merge(c + r - N, 1, Integer::sum);
        }

        List<Integer> result = new ArrayList<>();
        int[] dr = {0, 0, 0, -1, -1, -1, 1, 1, 1};
        int[] dc = {0, -1, 1, 0, -1, 1, 0, -1, 1};
        // 对每个查询位置进行检查
        for (int[] q : queries) {
            int r = q[0], c = q[1];
            if (rowsOn.getOrDefault(r, 0) > 0 || colsOn.getOrDefault(c, 0) > 0 ||
                diagTLBR.getOrDefault(c - r, 0) > 0 ||
                diagBLTR.getOrDefault(c + r - N, 0) > 0) {
                result.add(1); // 灯照亮
            } else {
                result.add(0); // 灯未照亮
            }

            // 检查周围（含自身）九宫格内的灯并熄灭、更新状态
            for (int k = 0; k < 9; k++) {
                int nr = r + dr[k], nc = c + dc[k];
                long key = ((long) nr << 32) | (nc & 0xffffffffL);
                if (lampsOn.contains(key)) {
                    lampsOn.remove(key);
                    rowsOn.merge(nr, -1, Integer::sum);
                    colsOn.merge(nc, -1, Integer::sum);
                    diagTLBR.merge(nc - nr, -1, Integer::sum);
                    diagBLTR.merge(nc + nr - N, -1, Integer::sum);
                }
            }
        }
        return result;
    }
}
