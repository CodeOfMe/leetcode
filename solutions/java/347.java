// 347. Top K Frequent Elements
import java.util.*;

class Solution {
    // 忠实还原 Python 里 Counter(nums).most_common(k)：统计频率后按频率降序取前 k 个。
    public int[] topKFrequent(int[] nums, int k) {
        Map<Integer, Integer> cnt = new HashMap<>();
        for (int x : nums) cnt.merge(x, 1, Integer::sum);
        List<int[]> v = new ArrayList<>();
        for (Map.Entry<Integer, Integer> e : cnt.entrySet())
            v.add(new int[]{e.getKey(), e.getValue()});
        // 按频率降序排序
        v.sort((a, b) -> b[1] - a[1]);
        int[] res = new int[Math.min(k, v.size())];
        for (int i = 0; i < res.length; i++) res[i] = v.get(i)[0];
        return res;
    }
}
