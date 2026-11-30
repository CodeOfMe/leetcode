// 260. Single Number III
import java.util.*;
class Solution {
    // 统计每个元素出现次数，返回只出现一次的两个数（按首次出现顺序，与 Counter 一致）。
    public List<Integer> singleNumber(int[] nums) {
        Map<Integer, Integer> cnt = new HashMap<>();
        List<Integer> order = new ArrayList<>();   // 记录首次出现顺序
        for (int x : nums) {
            if (!cnt.containsKey(x)) order.add(x);
            cnt.merge(x, 1, Integer::sum);
        }
        List<Integer> res = new ArrayList<>();
        for (int x : order) {
            if (cnt.get(x) == 1) res.add(x);
        }
        return res;
    }
}
