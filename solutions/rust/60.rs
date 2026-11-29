// 60. Permutation Sequence
impl Solution {
    pub fn get_permutation(n: i32, k: i32) -> String {
        // 阶乘数系统：直接构造第 k 个排列
        let n = n as usize;
        let mut fact = vec![1i32; n + 1];
        for i in 1..=n {
            fact[i] = fact[i - 1] * i as i32;
        }
        let mut nums: Vec<i32> = (1..=n as i32).collect();
        let mut k = k - 1;
        let mut res = String::new();
        for pos in 0..n {
            let idx = (k / fact[n - 1 - pos]) as usize;
            k %= fact[n - 1 - pos];
            res.push(std::char::from_digit(nums[idx] as u32, 10).unwrap());
            nums.remove(idx);
        }
        res
    }
}
