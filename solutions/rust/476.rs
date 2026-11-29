// 476. Number Complement
impl Solution {
    // 计算 num 二进制表示（去掉前导 0）中每一位取反后的值，等价于与全 1 掩码异或
    pub fn find_complement(num: i32) -> i32 {
        let mut mask: u32 = 0;
        let mut v = num as u32;
        while v > 0 {
            mask = (mask << 1) | 1;
            v >>= 1;
        }
        ((num as u32) ^ mask) as i32
    }
}
