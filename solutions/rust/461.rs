// 461. Hamming Distance
impl Solution {
    // 把两者当 32 位二进制串，统计对应位不同的位数
    pub fn hamming_distance(x: i32, y: i32) -> i32 {
        let mut d = 0;
        for i in 0..32 {
            if ((x >> i) & 1) != ((y >> i) & 1) {
                d += 1;
            }
        }
        d
    }
}
