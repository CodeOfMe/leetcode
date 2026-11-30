// 523. Continuous Subarray Sum
use std::collections::HashSet;

// Python 风格的取模：结果符号与除数 k 一致（floor 取模）。
fn pymod(a: i32, k: i32) -> i32 {
    let r = a % k;
    if r != 0 && (r < 0) != (k < 0) {
        r + k
    } else {
        r
    }
}

impl Solution {
    // 检查是否存在长度至少为 2 的连续子数组，其和为 k 的倍数。
    pub fn check_subarray_sum(nums: Vec<i32>, k: i32) -> bool {
        let n = nums.len();
        // k 为 0：检查是否有两个相邻元素都为 0
        if k == 0 {
            for i in 1..n {
                if nums[i] == 0 && nums[i - 1] == 0 {
                    return true;
                }
            }
            return false;
        }

        let mut mods: HashSet<i32> = HashSet::new();
        let mut sm: i32 = 0;
        for (i, &num) in nums.iter().enumerate() {
            sm = pymod(sm + num, k); // 更新累计和对 k 取模

            // 忠实还原 Python 条件：
            // (sm in mods and num) or (i and not nums[i-1]) or (not sm and i)
            let cond = (mods.contains(&sm) && num != 0)
                || (i >= 1 && nums[i - 1] == 0)
                || (sm == 0 && i >= 1);
            if cond {
                return true;
            }

            mods.insert(sm); // 将当前余数加入集合
        }
        false
    }
}
