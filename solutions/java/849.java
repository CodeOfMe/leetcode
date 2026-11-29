// 849. Maximize Distance to Closest Person
import java.util.*;

class Solution {
    public int maxDistToClosest(int[] seats) {
        int n = seats.length;
        int[] d = new int[n];
        Arrays.fill(d, -1);   // 空位到最近的人的距离，-1 表示未记录

        int l = 0, left = 0;
        // 正向遍历，记录到左侧最近的人的距离
        for (int i = 0; i < n; i++) {
            if (seats[i] == 0) { if (left == 1) d[i] = ++l; }
            else { l = 0; left = 1; }
        }

        int r = 0, right = 0;
        // 反向遍历，若右侧更近则覆盖
        for (int i = n - 1; i >= 0; i--) {
            if (seats[i] == 0) { if (right == 1 && (d[i] == -1 || d[i] > r)) d[i] = ++r; }
            else { r = 0; right = 1; }
        }

        int ans = 0;
        for (int v : d) ans = Math.max(ans, v);
        return ans;
    }
}
