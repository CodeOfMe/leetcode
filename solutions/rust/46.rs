// 46. Permutations
impl Solution {
    // Python 版直接用 itertools.permutations。这里用标准回溯法生成全部排列。
    pub fn permute(nums: Vec<i32>) -> Vec<Vec<i32>> {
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
            if !used[i] {
                used[i] = true;
                path.push(nums[i]);
                Self::bt(nums, used, path, res);
                path.pop();
                used[i] = false;
            }
        }
    }
}
