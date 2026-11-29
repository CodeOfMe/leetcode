// 528. Random Pick with Weight
import java.util.*;
class Solution {
    // 保存权重前缀和对应区间，pickIndex 在 [1, sum] 内取随机数并二分定位区间。
    int[] lo, hi;
    int mn, mx;

    public Solution(int[] w) {
        int n = w.length;
        lo = new int[n];
        hi = new int[n];
        int sm = 0;
        for (int i = 0; i < n; i++) {
            lo[i] = sm;
            hi[i] = sm + w[i];
            sm += w[i];
        }
        mn = 1;
        mx = sm;
    }

    public int pickIndex() {
        // random.randint(mn, mx) 闭区间
        int num = (int)(Math.random() * (mx - mn + 1)) + mn;
        int l = 0, r = lo.length - 1;
        while (l <= r) {
            int mid = (l + r) / 2;
            if (hi[mid] < num) l = mid + 1;
            else if (num <= lo[mid]) r = mid - 1;
            else return mid;
        }
        return -1;
    }
}
