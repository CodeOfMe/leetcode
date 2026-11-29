// 731. My Calendar II
import java.util.*;

class MyCalendarTwo {
    /**
     * MyCalendarTwo 类用于管理两个重叠区间，实现日程安排功能。
     */
    List<int[]> overlaps; // 重叠区间列表
    List<int[]> calendar; // 日程安排列表

    public MyCalendarTwo() {
        // 初始化时创建空的重叠区间列表和日程安排列表。
        overlaps = new ArrayList<>();
        calendar = new ArrayList<>();
    }

    /**
     * 预约一个新的日程，并检查是否有与现有日程冲突的部分，若有则返回 false；
     * 否则将重叠部分加入重叠区间列表，并把日程加入日程安排列表。
     */
    public boolean book(int start, int end) {
        for (int[] o : overlaps) {
            if (start < o[1] && end > o[0]) { // 检查是否有新的重叠
                return false;
            }
        }

        for (int[] c : calendar) {
            if (start < c[1] && end > c[0]) { // 确认新预定是否与现有日程有冲突
                overlaps.add(new int[]{Math.max(start, c[0]), Math.min(end, c[1])}); // 记录重叠区间
            }
        }

        calendar.add(new int[]{start, end}); // 添加新的日程安排
        return true;
    }
}
