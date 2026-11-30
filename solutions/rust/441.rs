// 441. Arranging Coins
// 贪心：逐层累加硬币数，累加和超过 n 时停止，返回可放置的层数。
impl Solution {
    pub fn arrange_coins(n: i32) -> i32 {
        let mut sm: i64 = 0; // 当前累加和
        let mut res: i32 = 0; // 最多层数
        let mut i: i64 = 1;
        while i <= n as i64 {
            sm += i; // 累加当前层的硬币数
            if sm > n as i64 {
                break; // 超过 n 则停止
            }
            res += 1; // 层数加一
            i += 1;
        }
        res
    }
}
