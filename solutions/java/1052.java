// 1052. Grumpy Bookstore Owner
import java.util.*;

class Solution {
    // 滑动窗口求愤怒时段变平静后的最大增益
    public int maxSatisfied(int[] customers, int[] grumpy, int x) {
        int dif = 0, mx = 0;
        for (int j = 0; j < x; j++) dif += customers[j] * grumpy[j];
        mx = dif;
        for (int j = x; j < grumpy.length; j++) {
            dif += customers[j] * grumpy[j] - customers[j - x] * grumpy[j - x];
            mx = Math.max(mx, dif);
        }
        int base = 0;
        for (int j = 0; j < grumpy.length; j++)
            if (grumpy[j] == 0) base += customers[j];
        return base + mx;
    }
}
