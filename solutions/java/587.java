// 587. Erect the Fence
import java.util.*;

class Solution {
    // Andrew 单调链求凸包顶点
    private long cross(int[] o, int[] a, int[] b) {
        // 计算 OA 和 OB 向量的叉积（三维向量积的 z 分量）
        return (long) (a[0] - o[0]) * (b[1] - o[1]) - (long) (a[1] - o[1]) * (b[0] - o[0]);
    }

    public List<List<Integer>> outerTrees(int[][] trees) {
        int n = trees.length;
        if (n <= 1) {
            List<List<Integer>> out = new ArrayList<>();
            for (int[] p : trees) out.add(Arrays.asList(p[0], p[1]));
            return out;
        }
        // 按字典序排序点集
        Arrays.sort(trees, (p, q) -> p[0] != q[0] ? p[0] - q[0] : p[1] - q[1]);

        // 构建下凸包
        LinkedList<int[]> lower = new LinkedList<>();
        for (int[] p : trees) {
            while (lower.size() >= 2 && cross(lower.get(lower.size() - 2), lower.getLast(), p) < 0)
                lower.removeLast();
            lower.addLast(p);
        }
        // 构建上凸包
        LinkedList<int[]> upper = new LinkedList<>();
        for (int i = n - 1; i >= 0; i--) {
            while (upper.size() >= 2 && cross(upper.get(upper.size() - 2), upper.getLast(), trees[i]) < 0)
                upper.removeLast();
            upper.addLast(trees[i]);
        }

        // 合并去重
        TreeSet<List<Integer>> hull = new TreeSet<>((a, b) ->
                a.get(0) != b.get(0) ? a.get(0) - b.get(0) : a.get(1) - b.get(1));
        for (int[] p : lower) hull.add(Arrays.asList(p[0], p[1]));
        for (int[] p : upper) hull.add(Arrays.asList(p[0], p[1]));
        return new ArrayList<>(hull);
    }
}
