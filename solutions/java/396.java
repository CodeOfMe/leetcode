// 396. Rotate Function
class Solution {
    // 计算数组 A 的最大旋转函数值。
    // 1. 初始化最大值 mx 与元素总和 sm，遍历得到初始值 F(0) = sum(i * A[i])。
    // 2. 从第二个元素开始用递推式 curr = curr - sm + A[i-1] * n 更新当前累积值，
    //    同时与 mx 比较更新最大值。
    // 3. 返回最终的最大旋转函数值。
    // 中间量可能超出 int（Python 里是任意精度整数），这里用 long 计算。
    public int maxRotateFunction(int[] A) {
        long mx = 0, sm = 0;
        for (int i = 0; i < A.length; i++) {
            sm += A[i];
            mx += (long) i * A[i];
        }
        long curr = mx;
        for (int i = 1; i < A.length; i++) {
            curr = curr - sm + (long) A[i - 1] * A.length;
            mx = Math.max(mx, curr);
        }
        return (int) mx;
    }
}
