// 174. Dungeon Game
impl Solution {
    // 从右下角向左上角反向遍历，原地改写 dungeon 为所需最少生命值
    pub fn calculate_minimum_hp(mut dungeon: Vec<Vec<i32>>) -> i32 {
        let m = dungeon.len();
        let n = dungeon[0].len();
        for i in (0..m).rev() {
            for j in (0..n).rev() {
                if i == m - 1 && j == n - 1 {
                    dungeon[i][j] = (1 - dungeon[i][j]).max(1);
                } else if j == n - 1 {
                    dungeon[i][j] = (dungeon[i + 1][j] - dungeon[i][j]).max(1);
                } else if i == m - 1 {
                    dungeon[i][j] = (dungeon[i][j + 1] - dungeon[i][j]).max(1);
                } else {
                    let t = dungeon[i + 1][j].min(dungeon[i][j + 1]);
                    dungeon[i][j] = (t - dungeon[i][j]).max(1);
                }
            }
        }
        dungeon[0][0]
    }
}
