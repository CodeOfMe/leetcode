// 29. Divide Two Integers
impl Solution {
    pub fn divide(dividend: i32, divisor: i32) -> i32 {
        // 判断结果正负号
        let positive = (dividend < 0) == (divisor < 0);
        let mut a: i64 = (dividend as i64).abs();
        let b: i64 = (divisor as i64).abs();
        let mut res: i64 = 0;

        while a >= b {
            let mut temp = b;
            let mut i: i64 = 1;
            // 快速减法：temp 不断左移倍增
            while a >= temp {
                a -= temp;
                res += i;
                i <<= 1;
                temp <<= 1;
            }
        }

        if !positive {
            res = -res;
        }

        // 钳制到 [-2^31, 2^31-1]，溢出时按 LeetCode 约定返回 i32::MAX
        if res > i32::MAX as i64 {
            i32::MAX
        } else if res < i32::MIN as i64 {
            i32::MIN
        } else {
            res as i32
        }
    }
}
