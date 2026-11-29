// 300. Longest Increasing Subsequence
impl Solution {
    pub fn length_of_lis(nums: Vec<i32>) -> i32 {
        // 贪心 + 二分：tails 存各长度递增子序列的最小结尾，size 为当前最长长度
        let mut tails = vec![0i32; nums.len()];
        let mut size = 0usize;
        for &x in &nums {
            // 在 tails[..size] 中二分找第一个 >= x 的位置 i
            let mut i = 0usize;
            let mut j = size;
            while i != j {
                let m = (i + j) / 2;
                if tails[m] < x {
                    i = m + 1;
                } else {
                    j = m;
                }
            }
            tails[i] = x;
            size = (i + 1).max(size);
        }
        size as i32
    }
}
