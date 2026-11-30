// 675. Cut Off Trees for Golf Event
package sol

import "sort"

// 用 0-1 BFS 计算从起点到终点的最短距离。向目标方向的边权 0（压入队首），
// 远离目标的边权 1（压入队尾）。用切片模拟双端队列。
func hadlocks(forest [][]int, sr, sc, tr, tc int) int {
    R, C := len(forest), len(forest[0])
    processed := map[[2]int]bool{}
    type node struct{ detours, r, c int }
    dq := []node{{0, sr, sc}}
    for len(dq) > 0 {
        cur := dq[0]
        dq = dq[1:]
        key := [2]int{cur.r, cur.c}
        if !processed[key] {
            processed[key] = true
            r, c := cur.r, cur.c
            if r == tr && c == tc {
                return abs(sr-tr) + abs(sc-tc) + 2*cur.detours
            }
            dirs := [4][3]int{{r - 1, c, b2i(r > tr)}, {r + 1, c, b2i(r < tr)},
                {r, c - 1, b2i(c > tc)}, {r, c + 1, b2i(c < tc)}}
            for _, d := range dirs {
                nr, nc, closer := d[0], d[1], d[2]
                if nr >= 0 && nr < R && nc >= 0 && nc < C && forest[nr][nc] != 0 {
                    if closer == 1 {
                        dq = append([]node{{cur.detours, nr, nc}}, dq...)
                    } else {
                        dq = append(dq, node{cur.detours + 1, nr, nc})
                    }
                }
            }
        }
    }
    return -1
}

func b2i(b bool) int {
    if b {
        return 1
    }
    return 0
}

func abs(x int) int {
    if x < 0 {
        return -x
    }
    return x
}

// 把所有树按高度排序，依次累加相邻两点间最短距离。
func cutOffTree(forest [][]int) int {
    type tree struct{ h, r, c int }
    var trees []tree
    for r, row := range forest {
        for c, v := range row {
            if v > 1 {
                trees = append(trees, tree{v, r, c})
            }
        }
    }
    sort.Slice(trees, func(i, j int) bool {
        if trees[i].h != trees[j].h {
            return trees[i].h < trees[j].h
        }
        if trees[i].r != trees[j].r {
            return trees[i].r < trees[j].r
        }
        return trees[i].c < trees[j].c
    })
    sr, sc, ans := 0, 0, 0
    for _, t := range trees {
        d := hadlocks(forest, sr, sc, t.r, t.c)
        if d < 0 {
            return -1
        }
        ans += d
        sr, sc = t.r, t.c
    }
    return ans
}
