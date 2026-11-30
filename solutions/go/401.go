// 401. Binary Watch
package sol

import (
    "fmt"
    "math/bits"
)

// 遍历小时 0..11 与分钟 0..59，统计二进制里 1 的个数之和等于 num 的组合。
func readBinaryWatch(num int) []string {
    res := []string{}
    for h := 0; h < 12; h++ {
        for m := 0; m < 60; m++ {
            if bits.OnesCount(uint(h))+bits.OnesCount(uint(m)) == num {
                res = append(res, fmt.Sprintf("%d:%02d", h, m))
            }
        }
    }
    return res
}
