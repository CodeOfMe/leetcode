// 480. Sliding Window Median
import java.util.*;
class Solution {
    // 维护有序窗口：先排序初始窗口，每次移除最左元素 a 并插入新元素 b，
    // 中位数取 window[k/2] 与 window[k-k/2-1] 的平均（对应 Python 的 window[~(k//2)]）
    public double[] medianSlidingWindow(int[] nums, int k) {
        List<Integer> window = new ArrayList<>();
        for (int i = 0; i < k; i++) window.add(nums[i]);
        Collections.sort(window);
        List<Double> medians = new ArrayList<>();
        for (int idx = 0; idx + k - 1 < nums.length; idx++) {
            int a = nums[idx];
            int b = nums[idx + k - 1];
            int mid1 = k / 2;
            int mid2 = k - k / 2 - 1;
            medians.add(((double) window.get(mid1) + (double) window.get(mid2)) / 2.0);
            // 移除最左元素 a（remove 删除第一个匹配）
            window.remove(Integer.valueOf(a));
            // 插入 b 并保持有序（bisect.insort）
            int pos = Collections.binarySearch(window, b);
            if (pos < 0) pos = -pos - 1;
            window.add(pos, b);
        }
        double[] res = new double[medians.size()];
        for (int i = 0; i < medians.size(); i++) res[i] = medians.get(i);
        return res;
    }
}
