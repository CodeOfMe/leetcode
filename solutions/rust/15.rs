// 15. 3Sum
use std::collections::HashSet;

impl Solution {
    // 排序后双指针，配合 HashSet 去重（忠实还原 Python）
    pub fn three_sum(mut nums: Vec<i32>) -> Vec<Vec<i32>> {
        nums.sort_unstable();
        let n = nums.len();
        let mut res: Vec<Vec<i32>> = Vec::new();
        let mut res_set: HashSet<[i32; 3]> = HashSet::new();
        let mut i = 0;
        while i + 2 < n {
            let mut l = i + 1;
            let mut r = n - 1;
            while l < r {
                let sm = nums[i] + nums[l] + nums[r];
                if sm < 0 {
                    l += 1;
                } else if sm > 0 {
                    r -= 1;
                } else {
                    let t = [nums[i], nums[l], nums[r]];
                    if !res_set.contains(&t) {
                        res_set.insert(t);
                        res.push(vec![nums[i], nums[l], nums[r]]);
                    }
                    l += 1;
                    r -= 1;
                }
            }
            i += 1;
        }
        res
    }
}
