// 789. Escape The Ghosts
impl Solution {
    // 你能比所有幽灵更快到达目标则成功逃脱
    pub fn escape_ghosts(ghosts: Vec<Vec<i32>>, target: Vec<i32>) -> bool {
        // 起点(原点)到目标的曼哈顿距离
        let d = target[0].abs() + target[1].abs();
        for g in &ghosts {
            // 任一幽灵能在你之前或同时到达目标，则失败
            if (g[0] - target[0]).abs() + (g[1] - target[1]).abs() <= d {
                return false;
            }
        }
        true
    }
}
