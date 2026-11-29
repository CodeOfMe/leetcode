// 495. Teemo Attacking
package sol

import "sort"

func findPoisonedDuration(timeSeries []int, poisonDuration int) int {
    // 排序后逐段累加：每段贡献 (本次结束点 - 上一结束点)，重叠被裁剪。
    sort.Ints(timeSeries)
    result, upperLimit := 0, 0
    for _, time := range timeSeries {
        if time > upperLimit {
            upperLimit = time
        }
        result += time + poisonDuration - upperLimit
        upperLimit = time + poisonDuration
    }
    return result
}
