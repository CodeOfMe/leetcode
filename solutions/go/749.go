// 749. Contain Virus
package sol

// 忠实还原 Python：反复隔离边界最大的感染区，然后让其余感染区扩散，直到无新感染。
// grid 值：1=活跃感染，0=未感染，2=已隔离。
func containVirus(grid [][]int) int {
    if len(grid) == 0 {
        return 0
    }
    N, M := len(grid), len(grid[0])
    dr := []int{-1, 1, 0, 0}
    dc := []int{0, 0, -1, 1}
    inb := func(r, c int) bool { return r >= 0 && r < N && c >= 0 && c < M }

    // 找出所有由 1 构成的连通区域
    regions := func() [][][2]int {
        var regs [][][2]int
        seen := make([][]bool, N)
        for i := range seen {
            seen[i] = make([]bool, M)
        }
        for r := 0; r < N; r++ {
            for c := 0; c < M; c++ {
                if grid[r][c] == 1 && !seen[r][c] {
                    var reg [][2]int
                    front := [][2]int{{r, c}}
                    seen[r][c] = true
                    for len(front) > 0 {
                        cur := front[len(front)-1]
                        front = front[:len(front)-1]
                        reg = append(reg, cur)
                        for d := 0; d < 4; d++ {
                            rr, cc := cur[0]+dr[d], cur[1]+dc[d]
                            if inb(rr, cc) && grid[rr][cc] == 1 && !seen[rr][cc] {
                                seen[rr][cc] = true
                                front = append(front, [2]int{rr, cc})
                            }
                        }
                    }
                    regs = append(regs, reg)
                }
            }
        }
        return regs
    }

    // 区域边界（值为 0 的相邻格）
    boundary := func(reg [][2]int) map[[2]int]bool {
        bound := map[[2]int]bool{}
        for _, rc := range reg {
            for d := 0; d < 4; d++ {
                rr, cc := rc[0]+dr[d], rc[1]+dc[d]
                if inb(rr, cc) && grid[rr][cc] == 0 {
                    bound[[2]int{rr, cc}] = true
                }
            }
        }
        return bound
    }

    // 隔离区域所需墙数
    regWalls := func(reg [][2]int, bound map[[2]int]bool) int {
        rs := map[[2]int]bool{}
        for _, rc := range reg {
            rs[rc] = true
        }
        w := 0
        for rc := range bound {
            for d := 0; d < 4; d++ {
                rr, cc := rc[0]+dr[d], rc[1]+dc[d]
                if inb(rr, cc) && grid[rr][cc] == 1 && rs[[2]int{rr, cc}] {
                    w++
                }
            }
        }
        return w
    }

    gwalls := 0
    for {
        regs := regions()
        if len(regs) == 0 {
            break
        }
        // 找出边界最大的区域（并列取先出现者，与 Python max 一致）
        best, bestb := -1, -1
        bs := make([]map[[2]int]bool, len(regs))
        for i, reg := range regs {
            bs[i] = boundary(reg)
            if len(bs[i]) > bestb {
                bestb, best = len(bs[i]), i
            }
        }
        gwalls += regWalls(regs[best], bs[best])
        for _, rc := range regs[best] {
            grid[rc[0]][rc[1]] = 2 // 隔离
        }
        // 新的感染扩散
        infected := map[[2]int]bool{}
        for r := 0; r < N; r++ {
            for c := 0; c < M; c++ {
                if grid[r][c] == 1 {
                    for d := 0; d < 4; d++ {
                        rr, cc := r+dr[d], c+dc[d]
                        if inb(rr, cc) && grid[rr][cc] == 0 {
                            infected[[2]int{rr, cc}] = true
                        }
                    }
                }
            }
        }
        for rc := range infected {
            grid[rc[0]][rc[1]] = 1
        }
        if len(infected) == 0 {
            break
        }
    }
    return gwalls
}
