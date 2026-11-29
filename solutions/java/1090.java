// 1090. Largest Values From Labels
import java.util.*;
class Solution {
    // 用最大堆按 value 贪心选取，忠实还原 Python 的堆解法。
    public int largestValsFromLabels(int[] values, int[] labels, int num_wanted, int use_limit) {
        Map<Integer, Integer> cnt = new HashMap<>(); // 记录每个标签的使用次数

        // 构建最大堆（按 value），堆元素为 {value, label}
        PriorityQueue<int[]> heap = new PriorityQueue<>((a, b) -> b[0] - a[0]);
        for (int i = 0; i < values.length; i++)
            heap.offer(new int[]{values[i], labels[i]});

        int use = 0, sm = 0; // 使用次数和总和
        // 当剩余想要的数量大于零且堆中还有元素时
        while (use < num_wanted && !heap.isEmpty()) {
            int[] e = heap.poll(); // 弹出当前最大的值及其标签
            int a = e[0], b = e[1];
            if (cnt.getOrDefault(b, 0) < use_limit) { // 检查该标签是否已达到限制
                sm += a;                              // 更新总和
                use += 1;                             // 增加使用次数
                cnt.merge(b, 1, Integer::sum);        // 标记此标签已被使用一次
            }
        }
        return sm;
    }
}
