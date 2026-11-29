// 752. Open the Lock
package sol

// 广度优先搜索所有转盘状态。moved 是已访问/禁用集合，逐层扩展直到命中 target。
// 状态是 4 位数字串，用整数 0..9999 编码，配 visited 数组。
func openLock(deadends []string, target string) int {
    moved := make([]bool, 10000)
    for _, d := range deadends {
        moved[atoi4(d)] = true
    }
    // 起始状态 "0000" 在禁用列表中直接失败
    if moved[0] {
        return -1
    }
    tgt := atoi4(target)
    if tgt == 0 {
        return 0
    }

    // 每一位 +1/-1 的转盘移动表
    move := [10][2]int{}
    for i := 0; i < 10; i++ {
        move[i][0] = (i + 1) % 10
        move[i][1] = (i + 9) % 10
    }

    q := []int{0}
    moved[0] = true
    cnt := 0
    for len(q) > 0 {
        cnt++
        var newq []int
        for _, s := range q {
            d := [4]int{s / 1000, (s / 100) % 10, (s / 10) % 10, s % 10}
            for i := 0; i < 4; i++ {
                orig := d[i]
                for k := 0; k < 2; k++ {
                    d[i] = move[orig][k]
                    cur := d[0]*1000 + d[1]*100 + d[2]*10 + d[3]
                    if !moved[cur] {
                        if cur == tgt {
                            return cnt
                        }
                        moved[cur] = true
                        newq = append(newq, cur)
                    }
                }
                d[i] = orig
            }
        }
        q = newq
    }
    return -1
}

func atoi4(s string) int {
    v := 0
    for _, c := range s {
        v = v*10 + int(c-'0')
    }
    return v
}
