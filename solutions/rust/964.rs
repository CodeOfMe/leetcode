// 964. Least Operators to Express Number
impl Solution {
    // 计算用 x 的加减乘除表示目标值 y 的最小操作次数。
    // 按 x 进制逐位处理：divmod 得到当前位 cur 与高位 y。
    // k 表示当前层级（x 的幂）。pos/neg 分别记录到当前层为止、
    // 该位取正/取负（进位）所需的最小操作数。
    pub fn least_ops_express_target(x: i32, y: i32) -> i32 {
        let mut pos = 0i32;
        let mut neg = 0i32;
        let mut k = 0i32;
        let mut y = y;
        while y != 0 {
            let cur = y % x;
            y /= x;
            if k > 0 {
                let npos = (cur * k + pos).min((cur + 1) * k + neg);
                let nneg = ((x - cur) * k + pos).min((x - cur - 1) * k + neg);
                pos = npos;
                neg = nneg;
            } else {
                // 初始层：x^0=1，每个 1 需 2 次操作
                pos = cur * 2;
                neg = (x - cur) * 2;
            }
            k += 1;
        }
        pos.min(k + neg) - 1
    }
}
