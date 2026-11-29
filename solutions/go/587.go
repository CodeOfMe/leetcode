// 587. Erect the Fence
package sol

import "sort"

type pt587 struct{ x, y int }

// cross 计算 OA 和 OB 向量的叉积（三维向量积的 z 分量）
func cross587(o, a, b pt587) int {
    return (a.x-o.x)*(b.y-o.y) - (a.y-o.y)*(b.x-o.x)
}

// outerTrees Andrew 单调链求凸包顶点，返回去重后的点列表
func outerTrees(trees [][]int) [][]int {
    pts := make([]pt587, len(trees))
    for i, p := range trees {
        pts[i] = pt587{p[0], p[1]}
    }
    sort.Slice(pts, func(i, j int) bool {
        if pts[i].x != pts[j].x {
            return pts[i].x < pts[j].x
        }
        return pts[i].y < pts[j].y
    })

    n := len(pts)
    if n <= 1 {
        return trees
    }

    // 构建下凸包
    lower := []pt587{}
    for _, p := range pts {
        for len(lower) >= 2 && cross587(lower[len(lower)-2], lower[len(lower)-1], p) < 0 {
            lower = lower[:len(lower)-1]
        }
        lower = append(lower, p)
    }
    // 构建上凸包
    upper := []pt587{}
    for i := n - 1; i >= 0; i-- {
        for len(upper) >= 2 && cross587(upper[len(upper)-2], upper[len(upper)-1], pts[i]) < 0 {
            upper = upper[:len(upper)-1]
        }
        upper = append(upper, pts[i])
    }

    // 合并去重
    seen := map[pt587]bool{}
    for _, p := range lower {
        seen[p] = true
    }
    for _, p := range upper {
        seen[p] = true
    }
    keys := make([]pt587, 0, len(seen))
    for k := range seen {
        keys = append(keys, k)
    }
    sort.Slice(keys, func(i, j int) bool {
        if keys[i].x != keys[j].x {
            return keys[i].x < keys[j].x
        }
        return keys[i].y < keys[j].y
    })

    res := make([][]int, 0, len(keys))
    for _, k := range keys {
        res = append(res, []int{k.x, k.y})
    }
    return res
}
