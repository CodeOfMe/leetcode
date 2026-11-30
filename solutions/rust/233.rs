// 233. Number of Digit One
impl Solution {
    // 逐位统计 1 出现的次数，内部用 i64 避免中间累乘溢出
    pub fn count_digit_one(n: i32) -> i32 {
        if n <= 0 {
            return 0; // 输入小于等于 0 直接返回 0
        }
        let (mut q, mut x, mut ans): (i64, i64, i64) = (n as i64, 1, 0);
        while q > 0 {
            let digit = q % 10; // 当前位的数字
            q /= 10;            // 去掉末尾数字

            ans += q * x; // 低位贡献

            if digit == 1 {
                ans += n as i64 % x + 1; // 当前位为 1
            } else if digit > 1 {
                ans += x; // 当前位大于 1
            }

            x *= 10; // 进到下一位
        }
        ans as i32
    }
}
