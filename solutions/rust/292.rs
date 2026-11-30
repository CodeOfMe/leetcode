// 292. Nim Game
impl Solution {
    pub fn can_win_nim(n: i32) -> bool {
        // 只要 n 不是 4 的倍数先手就能赢
        n % 4 != 0
    }
}
