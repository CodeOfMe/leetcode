// 1109. Corporate Flight Bookings
import java.util.*;
class Solution {
    public int[] corpFlightBookings(int[][] bookings, int n) {
        int[] res = new int[n];
        // 把每条预订拆成两个事件：在 i-1 处 +k 开始，在 j 处 -k 结束
        int[][] events = new int[bookings.length * 2][2];
        int m = 0;
        for (int[] b : bookings) {
            events[m][0] = b[0] - 1; events[m][1] = b[2]; m++;
            events[m][0] = b[1];     events[m][1] = -b[2]; m++;
        }
        // 按位置排序，构造扫描线
        Arrays.sort(events, (a, b) -> Integer.compare(a[0], b[0]));
        int i = 0, cur = 0;
        for (int[] e : events) {
            int j = e[0];
            // 推进到当前事件位置，中间航班的值就是当前累计
            while (i < j) {
                res[i] = cur;
                i++;
            }
            cur += e[1];
        }
        return res;
    }
}
