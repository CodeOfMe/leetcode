// 396. Rotate Function
impl Solution {
    // 计算数组 A 的最大旋转函数值。
    // 1. 初始化最大值 mx 与元素总和 sm，遍历得到初始值 F(0) = sum(i * A[i])。
    // 2. 从第二个元素开始用递推式 curr = curr - sm + A[i-1] * n 更新当前累积值，
    //    同时与 mx 比较更新最大值。
    // 3. 返回最终的最大旋转函数值。
    // 中间量可能超出 i32（Python 里是任意精度整数），这里用 i64 计算。
    pub fn max_rotate_function(a: Vec<i32>) -> i32 {
        let n = a.len();
        let mut mx: i64 = 0;
        let mut sm: i64 = 0;
        for i in 0..n {
            sm += a[i] as i64;
            mx += i as i64 * a[i] as i64;
        }
        let mut curr = mx;
        for i in 1..n {
            curr = curr - sm + a[i - 1] as i64 * n as i64;
            if curr > mx {
                mx = curr;
            }
        }
        mx as i32
    }
}
