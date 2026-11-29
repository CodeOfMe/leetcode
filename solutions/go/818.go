// 818. Race Car
package sol

// BFS 分层搜索：状态是 (位置, 速度)，每层 cnt 加一；
// 每步要么加速 (pos+speed, speed*2)，要么原地反向 (pos, ±1)。
// 位置超出 [-20000, 20000] 的状态直接丢弃。
func racecar(target int) int {
    type state struct{ pos, speed int }
    q := []state{{0, 1}}
    used := map[[2]int]bool{{0, 1}: true}
    cnt := 0
    for len(q) > 0 {
        var newQ []state
        for _, s := range q {
            if s.pos == target {
                return cnt
            }
            if s.pos > 20000 || -20000 > s.pos {
                continue
            }
            a := [2]int{s.pos + s.speed, s.speed * 2}
            if !used[a] {
                newQ = append(newQ, state{a[0], a[1]})
                used[a] = true
            }
            if s.speed > 0 {
                r := [2]int{s.pos, -1}
                if !used[r] {
                    newQ = append(newQ, state{r[0], r[1]})
                    used[r] = true
                }
            } else if s.speed < 0 {
                r := [2]int{s.pos, 1}
                if !used[r] {
                    newQ = append(newQ, state{r[0], r[1]})
                    used[r] = true
                }
            }
        }
        q = newQ
        cnt++
    }
    return -1
}
