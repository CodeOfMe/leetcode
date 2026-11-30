// 396. Rotate Function
#include "common.h"

// 定义一个函数用于计算数组 A 的最大旋转函数值。
//
// 1. 初始化最大值 mx 和数组元素总和 sm。
// 2. 遍历数组，累加 i * A[i] 得到初始的旋转函数值 F(0)。
// 3. 用递推式 curr = curr - sm + A[i-1] * n 依次推出 F(1..n-1)，同时更新最大值。
//    中文注释：初始化当前的累积值 curr，从第二个元素开始迭代更新。
//    英文注释：Update curr by subtracting total sum and adding A[i-1] * n.
// 4. 返回最终的最大旋转函数值 mx。
//
// 中间量可能超出 int 范围，用 long long 计算（Python 里是任意精度整数）。
int maxRotateFunction(int* A, int ASize) {
    long long mx = 0, sm = 0;
    for (int i = 0; i < ASize; i++) {
        sm += A[i];
        mx += (long long)i * A[i];
    }
    long long curr = mx;
    for (int i = 1; i < ASize; i++) {
        curr = curr - sm + (long long)A[i - 1] * ASize;
        if (curr > mx) mx = curr;
    }
    return (int)mx;
}
