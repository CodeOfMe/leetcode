// 887. Super Egg Drop
impl Solution {
    // floors[e] 表示用 e 个鸡蛋、当前尝试次数下能检查的最大层数。
    // 每次尝试次数 +1，逆序更新各鸡蛋数对应的可覆盖层数，直到覆盖 N 层。
    pub fn super_egg_drop(k: i32, n: i32) -> i32 {
        let k = k as usize;
        let n = n as i64;
        let mut drops = 0i32;
        let mut floors = vec![0i64; k + 1];
        while floors[k] < n {
            // 对每个鸡蛋数 eggs，从 k 到 1 逆序更新
            for eggs in (1..=k).rev() {
                floors[eggs] += 1 + floors[eggs - 1];
            }
            drops += 1;
        }
        drops
    }
}
