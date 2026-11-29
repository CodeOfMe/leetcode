// 1138. Alphabet Board Path
impl Solution {
    pub fn alphabet_board_path(target: String) -> String {
        let (mut x, mut y) = (0i32, 0i32); // 当前位置坐标
        let mut res = String::new();
        for c in target.chars() {
            let idx = (c as u8 - b'a') as i32;
            let (xx, yy) = (idx / 5, idx % 5); // 目标坐标
            // 先左/上再下/右，避免 'z' 处越界
            if yy < y {
                for _ in 0..(y - yy) { res.push('L'); } // 左移
            }
            if xx > x {
                for _ in 0..(xx - x) { res.push('D'); } // 下移
            }
            if xx < x {
                for _ in 0..(x - xx) { res.push('U'); } // 上移
            }
            if yy > y {
                for _ in 0..(yy - y) { res.push('R'); } // 右移
            }
            res.push('!'); // 到达目标
            x = xx; y = yy;
        }
        res
    }
}
