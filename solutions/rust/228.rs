// 228. Summary Ranges
impl Solution {
    // 用 [start,end] 维护一个连续区间，断开时结算，末尾再结算一次
    pub fn summary_ranges(nums: Vec<i32>) -> Vec<String> {
        let mut res = Vec::new();
        if nums.is_empty() {
            return res;
        }
        let mut s0 = nums[0] as i64;
        let mut s1: i64 = 0;
        let mut has1 = false;
        for i in 0..nums.len() {
            let num = nums[i] as i64;
            if i > 0 && nums[i - 1] as i64 == num - 1 {
                s1 = num;
                has1 = true;
            } else if i > 0 {
                res.push(if has1 {
                    format!("{}->{}", s0, s1)
                } else {
                    format!("{}", s0)
                });
                s0 = num;
                has1 = false;
            }
            if i == nums.len() - 1 {
                res.push(if has1 {
                    format!("{}->{}", s0, s1)
                } else {
                    format!("{}", s0)
                });
            }
        }
        res
    }
}
