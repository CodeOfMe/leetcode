// 670. Maximum Swap
package sol

import "strconv"

// maximumSwap 枚举所有 i<j 的交换机会，取能得到的最大数字
func maximumSwap(num int) int {
    b := []byte(strconv.Itoa(num))
    res := num
    for i := 0; i < len(b)-1; i++ {
        for j := i + 1; j < len(b); j++ {
            if b[j] > b[i] {
                // 交换位置 i 与 j 上的数字后组成新数
                t := make([]byte, len(b))
                copy(t, b)
                t[i], t[j] = t[j], t[i]
                v, _ := strconv.Atoi(string(t))
                if v > res {
                    res = v
                }
            }
        }
    }
    return res
}
