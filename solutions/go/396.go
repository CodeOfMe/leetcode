// 396. Rotate Function
package sol

// maxRotateFunction 计算数组 A 的最大旋转函数值。
//
//  1. 初始化最大值 mx 与元素总和 sm，遍历得到初始值 F(0) = sum(i * A[i])。
//  2. 从第二个元素开始，用递推式 curr = curr - sm + A[i-1] * n 更新当前累积值，
//     并与 mx 比较更新最大值。
//  3. 返回最终的最大旋转函数值。
//
// 中间量可能超出 32 位（Python 里是任意精度整数），这里用 int64 计算。
func maxRotateFunction(A []int) int {
    var mx, sm int64 = 0, 0
    for i := range A {
        sm += int64(A[i])
        mx += int64(i) * int64(A[i])
    }
    curr := mx
    n := int64(len(A))
    for i := 1; i < len(A); i++ {
        curr = curr - sm + int64(A[i-1])*n
        if curr > mx {
            mx = curr
        }
    }
    return int(mx)
}
