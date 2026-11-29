// 1041. Robot Bounded In Circle
impl Solution {
    // 模拟四遍指令集，初始朝北，回到原点则有界
    pub fn is_robot_bounded(instructions: String) -> bool {
        let (mut x, mut y, mut dx, mut dy) = (0, 0, 0, 1);
        for _ in 0..4 {
            for ins in instructions.chars() {
                match ins {
                    'G' => { x += dx; y += dy; }
                    'L' => { let ndx = -dy; dy = dx; dx = ndx; }
                    _ => { let ndx = dy; dy = -dx; dx = ndx; }
                }
            }
        }
        x == 0 && y == 0
    }
}
