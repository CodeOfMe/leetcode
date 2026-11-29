// 1031. Maximum Sum of Two Non-Overlapping Subarrays
class Solution {
    // 固定长度为 L 的窗口做主循环，另一段（长度 M）用预处理的极值数组补齐：
    //   r[i] = 起点 >= i 的长度 M 窗口的最大和
    //   l[j] = 终点 <= j 的长度 M 窗口的最大和
    // 注意：预处理用的是 M（不是 L）。仓库里 python3/1031.py 被误改成 L，
    // 三个官方样例都过不了；这里移植的是正确版本（原始 commit 的写法）。
    public int maxSumTwoNoOverlap(int[] A, int L, int M) {
        int n = A.length;
        int[] l = new int[n];
        int[] r = new int[n];

        // r[i]：所有起点 >= i 的长度 M 窗口和的最大值
        int sm = 0;
        for (int i = 0; i < M - 1; i++) sm += A[i];
        for (int j = 0; j <= n - M; j++) {
            sm += A[j + M - 1];
            for (int i = 0; i <= j; i++) r[i] = Math.max(r[i], sm);
            sm -= A[j];
        }

        // l[j]：所有终点 <= j 的长度 M 窗口和的最大值
        sm = 0;
        for (int i = n - 1; i > n - M; i--) sm += A[i];
        for (int i = n - 1; i >= M - 1; i--) {
            sm += A[i - M + 1];
            for (int j = i + 1; j < n; j++) l[j] = Math.max(l[j], sm);
            sm -= A[i];
        }

        // 主循环：枚举长度 L 的窗口，左边或右边拼一个长度 M 的窗口
        sm = 0;
        for (int i = 0; i < L - 1; i++) sm += A[i];
        int res = 0;
        for (int j = 0; j <= n - L; j++) {
            sm += A[j + L - 1];
            if (j >= M) res = Math.max(res, sm + l[j - 1]);
            if (j + L < n) res = Math.max(res, sm + r[j + L]);
            sm -= A[j];
        }
        return res;
    }
}
