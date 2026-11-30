// 40. Combination Sum II
impl Solution {
    // 判断 path 是否已存在于 res 中
    fn path_in_res(res: &[Vec<i32>], path: &[i32]) -> bool {
        res.iter().any(|r| r.as_slice() == path)
    }

    // 忠实还原 Python 的 dfs：每次从候选列表里移除选中的元素再递归，
    // 用 path 去重保证组合唯一，i>1 且相邻相等时跳过。
    fn dfs(nums: &[i32], target: i32, index: usize, path: &[i32], res: &mut Vec<Vec<i32>>) {
        if target < 0 {
            return;
        }
        if target == 0 {
            if !Self::path_in_res(res, path) {
                res.push(path.to_vec());
            }
            return;
        }
        let n = nums.len();
        for i in index..n {
            if i > 1 && nums[i] == nums[i - 1] {
                continue;
            }
            // 构造 nums[:i] + nums[i+1:]（移除下标 i 的元素）
            let mut sub: Vec<i32> = Vec::with_capacity(n.saturating_sub(1));
            for k in 0..n {
                if k != i {
                    sub.push(nums[k]);
                }
            }
            let mut npath = path.to_vec();
            npath.push(nums[i]);
            Self::dfs(&sub, target - nums[i], i, &npath, res);
        }
    }

    pub fn combination_sum2(mut candidates: Vec<i32>, target: i32) -> Vec<Vec<i32>> {
        let mut res: Vec<Vec<i32>> = Vec::new();
        candidates.sort();
        Self::dfs(&candidates, target, 0, &[], &mut res);
        res
    }
}
