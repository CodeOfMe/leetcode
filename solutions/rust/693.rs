// 693. Binary Number with Alternating Bits
impl Solution {
    // n ^ (n>>1) 全为 1 时即为交替位
    pub fn has_alternating_bits(n: i32) -> bool {
        let x = (n as i64) ^ ((n as i64) >> 1);
        (x & (x + 1)) == 0
    }
}
