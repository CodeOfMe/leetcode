// 932. Beautiful Array
import java.util.*;
class Solution {
    // 递归构造：前半部分由 N-N//2 的美丽数组映射而来，偶数在前奇数在后
    public int[] beautifulArray(int N) {
        if (N == 1) return new int[]{1};
        int[] half = beautifulArray(N - N / 2);
        int[] res = new int[N];
        int p = 0;
        for (int i : half) { int v = i * 2; if (v <= N) res[p++] = v; }  // 偶数
        for (int i : half) res[p++] = i * 2 - 1;                         // 奇数
        return res;
    }
}
