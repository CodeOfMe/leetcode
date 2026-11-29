// 1009. Complement of Base 10 Integer
impl Solution {
    // 找覆盖 N 所有位的全 1 掩码 M，返回 N ^ M（对应 Python 递归 bitwiseComplement）。
    pub fn bitwise_complement(n: i32) -> i32 {
        if n == 0 {
            return 1;
        }
        let (mut m_mask, mut m) = (0i32, 0u32);
        while !(m_mask != 0 && m_mask >= n) {
            m_mask += 1 << m;
            m += 1;
        }
        n ^ m_mask
    }
}
