// 868. Binary Gap
impl Solution {
    // 计算二进制表示中相邻两个 1 之间的最大距离（按 MSB 优先遍历）
    pub fn binary_gap(n: i32) -> i32 {
        let mut bits = 0;
        let mut t = n;
        while t > 0 {
            bits += 1;
            t >>= 1;
        }
        let (mut pre, mut dist) = (0, 0);
        for i in 0..bits {
            let bit = (n >> (bits - 1 - i)) & 1; // 最高位起第 i 位
            if bit == 1 {
                dist = dist.max(i - pre);
                pre = i;
            }
        }
        dist
    }
}
