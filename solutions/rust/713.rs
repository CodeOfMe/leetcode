// 713. Subarray Product Less Than K
impl Solution {
    pub fn num_subarray_product_less_than_k(nums: Vec<i32>, k: i32) -> i32 {
        let (mut l, mut res, mut cur) = (0usize, 0i32, 1i64); // 左边界、计数、累积乘积
        for i in 0..nums.len() {
            cur *= nums[i] as i64; // 加入当前元素
            while cur >= k as i64 && l < i {
                cur /= nums[l] as i64; // 收缩左边界
                l += 1;
            }
            if cur < k as i64 {
                res += (i - l + 1) as i32;
            }
        }
        res
    }
}
