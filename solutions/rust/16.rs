// 16. 3Sum Closest
impl Solution {
    // 排序后双指针，维护与 target 的最小差值（忠实还原 Python）
    pub fn three_sum_closest(mut nums: Vec<i32>, target: i32) -> i32 {
        let mut res = 0;
        let mut diff = i32::MAX;
        nums.sort_unstable();
        let n = nums.len();
        for i in 0..n {
            if i > 0 && nums[i] == nums[i - 1] { continue; } // 跳过重复元素
            let mut l = i + 1;
            let mut r = n - 1;
            while l < r {
                let sm = nums[i] + nums[l] + nums[r];
                let d = (sm - target).abs();
                if d < diff {
                    diff = d;
                    res = sm;
                }
                if sm < target {
                    l += 1;
                } else if sm > target {
                    r -= 1;
                } else {
                    return res; // 命中 target，直接返回
                }
            }
        }
        res
    }
}
