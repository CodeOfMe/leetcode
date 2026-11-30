// 7. Reverse Integer
impl Solution {
    pub fn reverse(x: i32) -> i32 {
        // 用 64 位保存反转结果，避免反转过程中溢出 32 位
        let sign: i64 = if x < 0 { -1 } else { 1 };
        let mut ax: i64 = sign * (x as i64); // 先取绝对值，负号最后乘回去

        let mut rev: i64 = 0;
        while ax > 0 {
            rev = rev * 10 + ax % 10; // 逐位反转
            ax /= 10;
        }
        let reversed_x = sign * rev;

        // 检查反转后的值是否在 32 位有符号整数范围内
        if (-2147483648i64..=2147483647i64).contains(&reversed_x) {
            reversed_x as i32
        } else {
            0
        }
    }
}
