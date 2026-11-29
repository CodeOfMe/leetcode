// 477. Total Hamming Distance
impl Solution {
    // 统计每个二进制位上 1 的个数 ones[i]，每个位贡献 ones[i]*(n-ones[i])
    pub fn total_hamming_distance(nums: Vec<i32>) -> i32 {
        let mut ones = [0i32; 32];
        let n = nums.len() as i32;
        for num in &nums {
            let mut v = *num as u32;
            let mut b = 0;
            while v > 0 {
                if v & 1 == 1 {
                    ones[b] += 1;
                }
                v >>= 1;
                b += 1;
            }
        }
        let mut res = 0;
        for one in ones {
            res += one * (n - one);
        }
        res
    }
}
