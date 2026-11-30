// 216. Combination Sum III
import java.util.*;
class Solution {
    // Python 用队列 pop(0)（FIFO 广度优先）：状态 (sm, path, index, k)
    public List<List<Integer>> combinationSum3(int k, int n) {
        List<List<Integer>> res = new ArrayList<>();
        Deque<int[]> qIdx = new ArrayDeque<>(); // {sm, k, index}
        List<List<Integer>> qPath = new ArrayList<>();
        ArrayDeque<List<Integer>> paths = new ArrayDeque<>();
        qIdx.add(new int[]{0, k, 0});
        paths.add(new ArrayList<>());
        while (!qIdx.isEmpty()) {
            int[] s = qIdx.pollFirst();
            List<Integer> path = paths.pollFirst();
            int sm = s[0], kv = s[1], index = s[2];
            for (int i = index; i < 9; i++) {
                int v = i + 1;
                if (sm + v < n && kv > 0) {
                    qIdx.addLast(new int[]{sm + v, kv - 1, i + 1});
                    List<Integer> np = new ArrayList<>(path); np.add(v);
                    paths.addLast(np);
                } else if (sm + v == n && kv == 1) {
                    List<Integer> cp = new ArrayList<>(path); cp.add(v);
                    res.add(cp);
                }
            }
        }
        return res;
    }
}
