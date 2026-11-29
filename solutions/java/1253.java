// 1253. Reconstruct a 2-Row Binary Matrix
import java.util.*;
class Solution {
    // 贪心：列和 2 两行都填 1；列和 1 优先填剩余容量较大的一行；容量不足或最终未归零返回空
    public List<List<Integer>> reconstructMatrix(int upper, int lower, int[] colsum) {
        int n = colsum.length;
        List<List<Integer>> res = new ArrayList<>();
        res.add(new ArrayList<>(Collections.nCopies(n, 0)));
        res.add(new ArrayList<>(Collections.nCopies(n, 0)));
        for (int j = 0; j < n; j++) {
            int sm = colsum[j];
            if (sm == 2) {
                if (upper == 0 || lower == 0) return new ArrayList<>();
                upper--; lower--;
                res.get(0).set(j, 1);
                res.get(1).set(j, 1);
            } else if (sm != 0) {
                if (upper == 0 && lower == 0) return new ArrayList<>();
                if (upper >= lower) { upper--; res.get(0).set(j, 1); }
                else { lower--; res.get(1).set(j, 1); }
            }
        }
        if (upper != 0 || lower != 0) return new ArrayList<>();
        return res;
    }
}
