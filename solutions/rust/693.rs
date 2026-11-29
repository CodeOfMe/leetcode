// 693. Binary Number with Alternating Bits
impl Solution {
    // n ^ (n>>1) 应该全为 1；全 1 时加 1 进位后为 0
    pub fn has_alternating_bits(n: i32) -> bool {
        let x = (n as i64) ^ ((n as i64) >> 1);
        (x & (x + 1)) == 0
    }
}
