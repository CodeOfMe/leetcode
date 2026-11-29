// 739. Daily Temperatures
import java.util.*;
class Solution {
    public int[] dailyTemperatures(int[] T) {
        // 参数: T 一维整数列表，表示每天的温度
        // 返回值: res 一维整数列表，表示等待升温天数
        int[] res = new int[T.length]; // 初始化结果数组，长度与输入T相同，默认为0
        // 初始化最小堆，按温度排序
        PriorityQueue<int[]> heap = new PriorityQueue<>((a, b) -> a[0] - b[0]);

        for (int j = 0; j < T.length; j++) { // 遍历温度列表
            int t = T[j];
            while (!heap.isEmpty() && heap.peek()[0] < t) { // 当堆顶元素小于当前温度时进行弹出操作
                int[] top = heap.poll(); // 弹出堆顶元素，并获取其索引和值
                int temp = top[0], i = top[1];
                res[i] = j - i; // 计算等待天数并存储在结果数组中
            }
            heap.offer(new int[]{t, j}); // 将当前温度及索引压入堆中
        }

        return res; // 返回最终的结果数组
    }
}
