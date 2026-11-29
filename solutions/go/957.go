// 957. Prison Cells After N Days
package sol

func prisonAfterNDays(cells []int, N int) []int {
    n := len(cells)
    cur := 0
    for i := 0; i < n; i++ {
        if cells[i] != 0 {
            cur |= 1 << i
        }
    }
    dayOf := map[int]int{} // 状态 -> 天数
    state := map[int]int{} // 天数 -> 状态
    day := 0
    for {
        if _, ok := dayOf[cur]; ok {
            break
        }
        dayOf[cur] = day
        state[day] = cur
        if day == N {
            return toVec957(cur, n)
        }
        day++
        nxt := 0 // 两端恒 0，内部看两侧
        for i := 1; i < n-1; i++ {
            a := (cur >> (i - 1)) & 1
            b := (cur >> (i + 1)) & 1
            if a == b {
                nxt |= 1 << i
            }
        }
        cur = nxt
    }
    start := dayOf[cur]
    period := day - start
    target := start + (N-start)%period
    return toVec957(state[target], n)
}

func toVec957(mask, n int) []int {
    r := make([]int, n)
    for i := 0; i < n; i++ {
        r[i] = (mask >> i) & 1
    }
    return r
}
