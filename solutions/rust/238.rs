// 238. Product of Array Except Self
impl Solution {
    pub fn product_except_self(nums: Vec<i32>) -> Vec<i32> {
        // 先正向算前缀积存入结果，再反向乘上后缀积
        let n = nums.len();
        let mut res = vec![0; n];
        let mut m = 1;
        for i in 0..n {
            // 计算前缀积
            res[i] = m;
            m *= nums[i];
        }
        m = 1;
        // 结果 = 前缀积 * 后缀积
        for i in (0..n).rev() {
            res[i] *= m;
            m *= nums[i];
        }
        res
    }
}
