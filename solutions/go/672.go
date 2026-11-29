// 672. Bulb Switcher II
package sol

func flipLights(n int, m int) int {
    // 灯位以 2/3 为模循环，只需考虑前 3 盏灯
    if n > 3 {
        n = 3
    }
    limit := 1 << n
    ops := 1 + m*n
    if limit < ops {
        return limit
    }
    return ops
}
