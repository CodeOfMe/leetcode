// 365. 水壶问题
import java.util.*;

class Solution {
    // 从 min(a,b) 往下暴力找最大公约数
    public int gcd(int a, int b) {
        for (int i = Math.min(a, b); i >= 1; i--) {
            if (a % i == 0 && b % i == 0) return i;
        }
        return 0;
    }

    public boolean canMeasureWater(int x, int y, int z) {
        int div = (x * y != 0) ? gcd(x, y) : 0;   // x,y 有零时 div 记为 0
        if (div != 0) return (z % div == 0) && (z <= x + y);
        return z == 0;
    }
}
