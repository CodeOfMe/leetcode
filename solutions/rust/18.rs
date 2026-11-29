// 18. 4Sum
use std::collections::HashSet;

impl Solution {
    // 排序后双层循环 + 双指针，用 HashSet 去重（忠实还原 Python）
    pub fn four_sum(mut nums: Vec<i32>, target: i32) -> Vec<Vec<i32>> {
        nums.sort_unstable();
        let n = nums.len();
        let mut res: Vec<Vec<i32>> = Vec::new();
        let mut res_set: HashSet<[i32; 4]> = HashSet::new();
        for i in 0..n.saturating_sub(1) {
            if i > 0 && nums[i] == nums[i - 1] { continue; } // 跳过重复元素
            for j in (i + 1)..n {
                let mut l = j + 1;
                let mut r = n - 1;
                while l < r {
                    let sm = nums[i] as i64 + nums[j] as i64 + nums[l] as i64 + nums[r] as i64;
                    if sm < target as i64 {
                        l += 1;
                    } else if sm > target as i64 {
                        r -= 1;
                    } else {
                        let t = [nums[i], nums[j], nums[l], nums[r]];
                        if !res_set.contains(&t) {
                            res_set.insert(t);
                            res.push(vec![nums[i], nums[j], nums[l], nums[r]]);
                        }
                        l += 1;
                        r -= 1;
                    }
                }
            }
        }
        res
    }
}
