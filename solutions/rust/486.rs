// 486. Predict the Winner
impl Solution {
    // DFS 模拟游戏：l/r 边界，p1/p2 得分，turn 是否为玩家1回合
    fn dfs(nums: &Vec<i32>, l: i32, r: i32, p1: i32, p2: i32, turn: bool) -> bool {
        if l > r {
            return p1 >= p2;
        }
        if turn {
            // 玩家1回合：选左或右，任一能赢即可
            Self::dfs(nums, l + 1, r, p1 + nums[l as usize], p2, false)
                || Self::dfs(nums, l, r - 1, p1 + nums[r as usize], p2, false)
        } else {
            // 玩家2回合：必须保证玩家1不能赢
            Self::dfs(nums, l + 1, r, p1, p2 + nums[l as usize], true)
                && Self::dfs(nums, l, r - 1, p1, p2 + nums[r as usize], true)
        }
    }

    pub fn predict_the_winner(nums: Vec<i32>) -> bool {
        Self::dfs(&nums, 0, nums.len() as i32 - 1, 0, 0, true)
    }
}
