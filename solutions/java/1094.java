// 1094. Car Pooling
import java.util.*;
class Solution {
    // 事件 (time, passenger_change)。Python 用最小堆按 (time, change) 弹出；
    // 这里把所有事件按 (time, change) 升序排序，等价于堆的弹出顺序。
    public boolean carPooling(int[][] trips, int capacity) {
        List<int[]> events = new ArrayList<>(); // {time, change}
        // 遍历每个行程，按上下车时间加入事件
        for (int[] t : trips) {
            int a = t[0], b = t[1], c = t[2];
            events.add(new int[]{b, a});   // 上车站点
            events.add(new int[]{c, -a});  // 下车站点（负数表示下车乘客）
        }
        events.sort((x, y) -> x[0] != y[0] ? x[0] - y[0] : x[1] - y[1]);

        int cur = 0; // 当前载客量
        // 遍历事件，处理每个事件
        for (int[] e : events) {
            cur += e[1];
            if (cur > capacity) return false; // 超过容量限制
        }
        return true; // 全程未超出载客量
    }
}
