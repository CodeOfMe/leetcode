// 935. Knight Dialer
package sol

func knightDialer(n int) int {
    // 滚动数组，每步根据骑士跳更新各数字结尾的路径数
    var x1, x2, x3, x4, x5, x6, x7, x8, x9, x0 int64 = 1, 1, 1, 1, 1, 1, 1, 1, 1, 1
    const MOD int64 = 1000000007
    for i := 1; i < n; i++ {
        nx1 := (x6 + x8) % MOD
        nx2 := (x7 + x9) % MOD
        nx3 := (x4 + x8) % MOD
        nx4 := (x7 + x9 + x0) % MOD
        var nx5 int64 = 0
        nx6 := (x1 + x7 + x0) % MOD
        nx7 := (x2 + x6) % MOD
        nx8 := (x1 + x7) % MOD
        nx9 := (x2 + x4) % MOD
        nx0 := (x4 + x6) % MOD
        x1, x2, x3, x4, x5, x6, x7, x8, x9, x0 = nx1, nx2, nx3, nx4, nx5, nx6, nx7, nx8, nx9, nx0
    }
    s := x1 + x2 + x3 + x4 + x5 + x6 + x7 + x8 + x9 + x0
    return int(s % MOD)
}
