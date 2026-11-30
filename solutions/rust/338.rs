// 338. Counting Bits
impl Solution {
    // 计算 0 到 num 之间每个数的二进制表示中 1 的个数
    pub fn count_bits(n: i32) -> Vec<i32> {
        let n = n as usize;
        let mut res = vec![0i32; n + 1];
        for i in 0..=n {
            // 统计 i 的二进制中 1 的个数
            let mut cnt = 0;
            let mut x = i;
            while x > 0 {
                cnt += (x & 1) as i32;
                x >>= 1;
            }
            res[i] = cnt;
        }
        res
    }
}
