// 630. Course Schedule III
import java.util.*;

class Solution {
    // 最多能完成的课程数：按结束时间排序，贪心 + 大顶堆。
    // 每次加入当前课程时长；若总时长超过该课程结束时间，则移除时长最大的一门。
    public int scheduleCourse(int[][] courses) {
        // 按结束时间排序
        Arrays.sort(courses, (a, b) -> a[1] - b[1]);

        PriorityQueue<Integer> pq = new PriorityQueue<>(Collections.reverseOrder()); // 大顶堆
        int start = 0; // 当前已完成课程的时间总和

        for (int[] c : courses) {
            int t = c[0], end = c[1];
            start += t;   // 加入当前课程所需时间
            pq.offer(t);

            while (start > end) {     // 总时长超过结束时间
                start -= pq.poll();   // 移除时长最大的课程
            }
        }
        return pq.size();
    }
}
