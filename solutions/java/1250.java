// 1250. Check If It Is a Good Array
import java.util.*;
class Solution {
    // 求全数组 GCD；GCD 为 1 则存在整数组合使和为 1（贝祖定理）
    public boolean isGoodArray(int[] nums) {
        int g = 0;
        for (int x : nums) g = gcd(g, x);
        return g == 1;
    }
    private int gcd(int a, int b) {
        while (b != 0) { int t = a % b; a = b; b = t; }
        return a;
    }
}
