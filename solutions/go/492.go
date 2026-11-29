// 492. Construct the Rectangle
package sol

import "math"

func constructRectangle(area int) []int {
    // 从平方根出发减小宽 w，直到整除 area，此时 l = area / w 最接近。
    s := int(math.Sqrt(float64(area)))
    l, w := s, s
    for l*w != area {
        if area%w == 0 {
            l = area / w
        } else {
            w--
        }
    }
    return []int{l, w}
}
