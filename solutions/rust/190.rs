// 190. Reverse Bits
impl Solution {
    // 把 32 位无符号整数的二进制位整体反转（对应 Python 的 bin(n)[2:].zfill(32)[::-1]）
    pub fn reverse_bits(x: u32) -> u32 {
        let mut n = x;
        let mut res: u32 = 0;
        for _ in 0..32 {
            res = (res << 1) | (n & 1);
            n >>= 1;
        }
        res
    }
}
