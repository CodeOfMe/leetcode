// 812. Largest Triangle Area
package sol

import "math"

// 枚举所有三点组合，用鞋带公式取绝对值的一半，取最大。
func largestTriangleArea(points [][]int) float64 {
    n := len(points)
    best := 0.0
    for a := 0; a < n; a++ {
        for b := a + 1; b < n; b++ {
            for c := b + 1; c < n; c++ {
                x1 := float64(points[a][0])
                y1 := float64(points[a][1])
                x2 := float64(points[b][0])
                y2 := float64(points[b][1])
                x3 := float64(points[c][0])
                y3 := float64(points[c][1])
                area := 0.5 * math.Abs(x2*y3+x1*y2+x3*y1-x3*y2-x2*y1-x1*y3)
                if area > best {
                    best = area
                }
            }
        }
    }
    return best
}
