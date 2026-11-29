// 77. Combinations
import java.util.*;
class Solution {
    // 忠实还原 Python 的 BFS 式逐数字扩展：维护当前组合集合，
    // 每加入一个数字 num，就把 num 追加到所有长度 < k 的已有组合后面。
    public List<List<Integer>> combine(int n, int k) {
        List<List<Integer>> bfs = new ArrayList<>();
        bfs.add(new ArrayList<>());   // 初始一个空组合
        for (int num = 1; num <= n; num++) {
            int base = bfs.size();
            for (int i = 0; i < base; i++) {
                List<Integer> cur = bfs.get(i);
                if (cur.size() < k) {
                    List<Integer> arr = new ArrayList<>(cur);
                    arr.add(num);
                    bfs.add(arr);
                }
            }
        }
        List<List<Integer>> res = new ArrayList<>();
        for (List<Integer> arr : bfs)
            if (arr.size() == k) res.add(arr);
        return res;
    }
}
