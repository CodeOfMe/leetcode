// 1232. Check If It Is a Straight Line
package sol

// checkStraightLine 判断所有点是否在同一直线上。
// Python 里比较相邻两点斜率是否全部相同（竖直线记为 inf），
// 这里用交叉相乘精确比较斜率，避免浮点误差，判定结果一致。
func checkStraightLine(coordinates [][]int) bool {
    // 第一对点的差作为基准斜率 (dx0, dy0)
    dx0 := coordinates[1][0] - coordinates[0][0]
    dy0 := coordinates[1][1] - coordinates[0][1]

    // 计算每两个连续点的斜率，若都相等则这些点在同一条直线上
    for i := 2; i < len(coordinates); i++ {
        dx := coordinates[i][0] - coordinates[i-1][0]
        dy := coordinates[i][1] - coordinates[i-1][1]
        // dy/dx == dy0/dx0 <=> dy*dx0 == dy0*dx（竖直线 dx==0 也自然覆盖）
        if dy*dx0 != dy0*dx {
            return false
        }
    }
    return true
}
