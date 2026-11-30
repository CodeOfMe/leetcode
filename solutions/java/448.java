// 448. Find All Numbers Disappeared in an Array
import java.util.*;
class Solution {
    // 标记出现过的数，收集 1..n 中缺失的（与 Python 集合差等价）
    public List<Integer> findDisappearedNumbers(int[] nums) {
        int n = nums.length;
        boolean[] seen = new boolean[n + 1];
        for (int x : nums) seen[x] = true;
        List<Integer> res = new ArrayList<>();
        for (int x = 1; x <= n; x++) if (!seen[x]) res.add(x);
        return res;
    }
}
