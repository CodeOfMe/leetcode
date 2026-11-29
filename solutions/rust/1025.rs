// 1025. Divisor Game
impl Solution {
    // 判断 N 是否为偶数：偶数先手必胜，奇数必败。
    pub fn divisor_game(n: i32) -> bool {
        n % 2 == 0
    }
}
