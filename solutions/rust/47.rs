// 47. Permutations II
impl Solution {
    // Python 版用集合去重生成全部不重复排列。这里先排序，再在回溯时对同一层重复值剪枝。
    pub fn permute_unique(mut nums: Vec<i32>) -> Vec<Vec<i32>> {
        nums.sort_unstable();
        let mut res: Vec<Vec<i32>> = Vec::new();
        let mut used = vec![false; nums.len()];
        let mut path: Vec<i32> = Vec::new();
        Self::bt(&nums, &mut used, &mut path, &mut res);
        res
    }

    fn bt(nums: &Vec<i32>, used: &mut Vec<bool>, path: &mut Vec<i32>, res: &mut Vec<Vec<i32>>) {
        if path.len() == nums.len() {
            res.push(path.clone());
            return;
        }
        for i in 0..nums.len() {
            if used[i] {
                continue;
            }
            // 跳过同一层重复值与前一个未被使用的相同值
            if i > 0 && nums[i] == nums[i - 1] && !used[i - 1] {
                continue;
            }
            used[i] = true;
            path.push(nums[i]);
            Self::bt(nums, used, path, res);
            path.pop();
            used[i] = false;
        }
    }
}
