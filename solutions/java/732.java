// 732. My Calendar III
import java.util.*;

class MyCalendarThree {
    /**
     * 初始化日历对象。
     * Initialize the calendar object.
     */
    List<int[]> times;

    public MyCalendarThree() {
        times = new ArrayList<>();
    }

    /**
     * 为给定的 start 和 end 添加一个预订。
     *
     * @param start 预订开始时间
     * @param end   预订结束时间
     * @return 返回当前最大重叠次数
     */
    public int book(int start, int end) {
        insort(new int[]{start, 1}); // 插入开始时间，权重为1（表示增加一个活动）
        insort(new int[]{end, -1});  // 插入结束时间，权重为-1（表示减少一个活动）

        int res = 0, cur = 0;
        for (int[] t : times) {
            cur += t[1];             // 累加当前活动数
            res = Math.max(res, cur); // 更新最大重叠次数
        }

        return res;
    }

    // 模拟 bisect.insort：按 (值, 权重) 升序插入到有序列表中
    private void insort(int[] item) {
        int lo = 0, hi = times.size();
        while (lo < hi) {
            int mid = (lo + hi) >>> 1;
            int[] m = times.get(mid);
            if (m[0] < item[0] || (m[0] == item[0] && m[1] <= item[1])) {
                lo = mid + 1;
            } else {
                hi = mid;
            }
        }
        times.add(lo, item);
    }
}
