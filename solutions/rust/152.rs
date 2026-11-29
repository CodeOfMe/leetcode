// 152. 乘积最大子数组
// 用 i64 做标准 max/min 乘积 DP, 结果与 Python 解等价。
impl Solution {
    pub fn max_product(nums: Vec<i32>) -> i32 {
        if nums.is_empty() {
            return 0;
        }
        let first = nums[0] as i64;
        let mut cur_max = first;
        let mut cur_min = first;
        let mut res = first;
        for &xi in nums.iter().skip(1) {
            let x = xi as i64;
            let a = cur_max * x;
            let b = cur_min * x;
            cur_max = x.max(a).max(b);
            cur_min = x.min(a).min(b);
            if cur_max > res {
                res = cur_max;
            }
        }
        res as i32
    }
}
