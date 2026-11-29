// 935. Knight Dialer
impl Solution {
    pub fn knight_dialer(n: i32) -> i32 {
        // 滚动数组，每步根据骑士跳更新各数字结尾的路径数
        let (mut x1, mut x2, mut x3, mut x4, mut x5, mut x6, mut x7, mut x8, mut x9, mut x0) =
            (1i64, 1, 1, 1, 1, 1, 1, 1, 1, 1);
        const MOD: i64 = 1_000_000_007;
        for _ in 1..n {
            let nx1 = (x6 + x8) % MOD;
            let nx2 = (x7 + x9) % MOD;
            let nx3 = (x4 + x8) % MOD;
            let nx4 = (x7 + x9 + x0) % MOD;
            let nx5 = 0;
            let nx6 = (x1 + x7 + x0) % MOD;
            let nx7 = (x2 + x6) % MOD;
            let nx8 = (x1 + x7) % MOD;
            let nx9 = (x2 + x4) % MOD;
            let nx0 = (x4 + x6) % MOD;
            x1 = nx1; x2 = nx2; x3 = nx3; x4 = nx4; x5 = nx5; x6 = nx6; x7 = nx7; x8 = nx8; x9 = nx9; x0 = nx0;
        }
        let s = x1 + x2 + x3 + x4 + x5 + x6 + x7 + x8 + x9 + x0;
        (s % MOD) as i32
    }
}
