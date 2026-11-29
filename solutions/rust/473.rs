// 473. Matchsticks to Square
impl Solution {
    // DFS：index 当前下标，edge 当前边剩余，count 还需完成的边数
    fn dfs(nums: &Vec<i32>, used: &mut Vec<bool>, l: i32, index: usize, edge: i32, count: i32) -> bool {
        for i in index..nums.len() {
            if used[i] || edge - nums[i] < 0 {
                continue;
            }
            used[i] = true; // 对应 Python 的 used | {i}
            let mut ok = false;
            if edge - nums[i] > 0 && Self::dfs(nums, used, l, i + 1, edge - nums[i], count) {
                ok = true;
            } else if (edge - nums[i] == 0 && (count != 0 && Self::dfs(nums, used, l, 1, l, count - 1))) || count == 0 {
                // 还原 Python 优先级：(A and B) or (not count)
                ok = true;
            }
            if ok {
                return true;
            }
            used[i] = false; // 回溯
        }
        false
    }

    pub fn makesquare(matchsticks: Vec<i32>) -> bool {
        let sm: i32 = matchsticks.iter().sum();
        if matchsticks.len() < 4 || sm % 4 != 0 {
            return false;
        }
        let l = sm / 4;
        let mut nums = matchsticks;
        nums.sort_by(|a, b| b.cmp(a)); // 降序，便于剪枝
        if nums[0] > l {
            return false;
        }
        let mut used = vec![false; nums.len()];
        used[0] = true;
        let a = nums[0] == l && Self::dfs(&nums, &mut used, l, 1, l, 1);
        a || Self::dfs(&nums, &mut used, l, 1, l - nums[0], 2)
    }
}
