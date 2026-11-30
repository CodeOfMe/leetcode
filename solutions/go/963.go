// 963. Minimum Area Rectangle II
package sol

import "math"

// 最小自由矩形面积：三重枚举顶点 i<j<k，若以 i 为直角顶点
// （向量 i->j 与 i->k 垂直）且第四点存在，则构成矩形，取最小面积。
type pair963 struct{ x, y int }

func minAreaFreeRect(points [][]int) float64 {
    st := map[pair963]bool{}
    for _, p := range points {
        st[pair963{p[0], p[1]}] = true
    }
    n := len(points)
    mn := math.Inf(1)
    for i := 0; i < n; i++ {
        x1, y1 := points[i][0], points[i][1]
        for j := i + 1; j < n; j++ {
            x2, y2 := points[j][0], points[j][1]
            for k := j + 1; k < n; k++ {
                x3, y3 := points[k][0], points[k][1]
                // 检查 i 处是否为直角：(x3-x1)*(x2-x1)+(y3-y1)*(y2-y1)==0
                if (x3-x1)*(x2-x1)+(y3-y1)*(y2-y1) != 0 {
                    continue
                }
                x4, y4 := x3+(x2-x1), y3+(y2-y1)
                if !st[pair963{x4, y4}] {
                    continue
                }
                a1 := math.Sqrt(float64((x2-x1)*(x2-x1) + (y2-y1)*(y2-y1)))
                a2 := math.Sqrt(float64((x3-x1)*(x3-x1) + (y3-y1)*(y3-y1)))
                mn = math.Min(mn, a1*a2)
            }
        }
    }
    if math.IsInf(mn, 1) {
        return 0
    }
    return mn
}
