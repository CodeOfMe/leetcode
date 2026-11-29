// 672. Bulb Switcher II
import java.util.*;
class Solution {
    // 灯位以 2/3 为模循环，只需考虑前 3 盏灯；组合数与操作次数上界取 min。
    public int flipLights(int n, int m) {
        n = Math.min(n, 3);
        return Math.min(1 << n, 1 + m * n);
    }
}
