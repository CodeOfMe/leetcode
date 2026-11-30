// 974. Subarray Sums Divisible by K
import java.util.*;
class Solution {
    public int subarraysDivByK(int[] A, int K) {
        // 前缀和取模计数，注意把负余数调整成非负以对齐 Python。
        int[] cnt = new int[K];
        int res = 0, sm = 0;
        cnt[0] = 1;
        for (int a : A) {
            sm = ((sm + a) % K + K) % K;
            cnt[sm]++;
            res += cnt[sm] - 1;
        }
        return res;
    }
}
