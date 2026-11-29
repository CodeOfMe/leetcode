// 869. Reordered Power of 2
import java.util.*;
class Solution {
    // 判断 N 重排数字后能否成为 2 的幂：与某个 2^c (c<32) 的数字计数相同即可
    public boolean reorderedPowerOf2(int N) {
        int[] target = digitCount(N);
        for (int c = 0; c < 32; c++) {
            if (Arrays.equals(digitCount(1 << c), target)) return true;
        }
        return false;
    }

    // 统计一个非负整数的各位数字计数
    private int[] digitCount(int x) {
        int[] cnt = new int[10];
        if (x == 0) { cnt[0] = 1; return cnt; }
        while (x > 0) { cnt[x % 10]++; x /= 10; }
        return cnt;
    }
}
