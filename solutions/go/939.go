// 939. Minimum Area Rectangle
package sol

import "sort"

func minAreaRect(points [][]int) int {
    // seen: base(y) -> (y -> 上一次出现的横坐标 x)
    seen := map[int]map[int]int{}
    pts := make([][2]int, len(points))
    for i, p := range points {
        pts[i] = [2]int{p[0], p[1]}
    }
    sort.Slice(pts, func(i, j int) bool {
        if pts[i][0] != pts[j][0] { return pts[i][0] < pts[j][0] }
        return pts[i][1] < pts[j][1]
    })
    res := -1
    baseX := -1
    bases := []int{}
    for _, p := range pts {
        x, y := p[0], p[1]
        if x != baseX {
            baseX = x
            bases = bases[:0]
        }
        for _, base := range bases {
            if _, ok := seen[base]; !ok {
                seen[base] = map[int]int{}
            }
            if px, ok := seen[base][y]; ok {
                area := (x - px) * (y - base)
                if res < 0 || area < res {
                    res = area
                }
            }
            seen[base][y] = x
        }
        bases = append(bases, y)
    }
    if res < 0 { return 0 }
    return res
}
