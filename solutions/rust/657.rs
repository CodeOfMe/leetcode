// 657. Robot Return to Origin
impl Solution {
    // 统计四个方向的位移，最终回到原点即返回 true
    pub fn judge_circle(moves: String) -> bool {
        let (mut x, mut y) = (0, 0);
        for c in moves.chars() {
            match c {
                'R' => x += 1,
                'L' => x -= 1,
                'U' => y += 1,
                'D' => y -= 1,
                _ => {}
            }
        }
        x == 0 && y == 0
    }
}
