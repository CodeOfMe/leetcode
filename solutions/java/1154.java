// 1154. Day of the Year
import java.util.*;
class Solution {
    public int dayOfYear(String date) {
        int[] cnt = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
        String[] p = date.split("-");
        int y = Integer.parseInt(p[0]);
        int m = Integer.parseInt(p[1]);
        int d = Integer.parseInt(p[2]);
        int days = d;
        for (int i = 0; i < m - 1; i++) days += cnt[i];
        if (m > 2) {
            if (y % 400 == 0) days += 1;
            else if (y % 100 == 0) { /* 非闰年 */ }
            else if (y % 4 == 0) days += 1;
        }
        return days;
    }
}
