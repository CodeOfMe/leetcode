// 120. Triangle
package sol

// minimumTotal 自顶向下逐层累加，每个位置取上一层左/右较小者，返回底行最小值
func minimumTotal(triangle [][]int) int {
    var prev []int // 上一层（已就地累加后的）
    for _, tri := range triangle {
        if prev != nil {
            for i, num := range tri {
                if i >= len(prev) {
                    // 落在上一层右侧之外，只能从左上累加
                    tri[i] = num + prev[i-1]
                } else if i == 0 {
                    // 首元素只能累加上一层首元素
                    tri[i] = num + prev[0]
                } else {
                    // 取上一层左、右较小者累加
                    tri[i] = num + min(prev[i-1], prev[i])
                }
            }
        }
        prev = tri // 更新前一层
    }
    last := triangle[len(triangle)-1]
    m := last[0]
    for _, v := range last[1:] {
        if v < m {
            m = v
        }
    }
    return m
}
