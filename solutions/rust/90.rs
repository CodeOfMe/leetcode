// 90. Subsets II
// 返回所有不重复子集：排序后回溯，同层跳过重复值实现去重
impl Solution {
    pub fn subsets_with_dup(mut nums: Vec<i32>) -> Vec<Vec<i32>> {
        nums.sort_unstable();
        let mut res: Vec<Vec<i32>> = Vec::new();
        let mut path: Vec<i32> = Vec::new();
        Self::backtrack(&nums, 0, &mut path, &mut res);
        res
    }

    fn backtrack(nums: &[i32], start: usize, path: &mut Vec<i32>, res: &mut Vec<Vec<i32>>) {
        res.push(path.clone()); // 当前路径即为一个子集
        for i in start..nums.len() {
            if i > start && nums[i] == nums[i - 1] {
                continue; // 同层去重
            }
            path.push(nums[i]);
            Self::backtrack(nums, i + 1, path, res);
            path.pop();
        }
    }
}
