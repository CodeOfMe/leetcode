// 201. Bitwise AND of Numbers Range
impl Solution {
    // 接受两个整数 m 和 n，返回它们之间所有整数的按位与结果
    pub fn range_bitwise_and(m: i32, n: i32) -> i32 {
        let (mut m, mut n) = (m, n);
        let mut i = 0; // 计数器 i 记录右移次数
        // 当 m 和 n 不相等时循环，不断右移找公共前缀
        while m != n {
            m >>= 1;
            n >>= 1;
            i += 1;
        }
        // 返回 m 左移 i 位的结果（m 非负且高位已清零，移位不溢出）
        m << i
    }
}
