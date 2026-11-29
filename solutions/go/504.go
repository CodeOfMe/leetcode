// 504. Base 7
package sol

import (
    "strconv"
)

func convertToBase7(num int) string {
    // 前导：正数空、零为 "0"、负数加负号；随后取绝对值循环取模 7。
    lead := ""
    if num > 0 {
        lead = ""
    } else if num == 0 {
        lead = "0"
    } else {
        lead = "-"
    }

    n := num
    if n < 0 {
        n = -n
    }
    res := []int{}
    for n != 0 {
        res = append(res, n%7)
        n /= 7
    }
    out := lead
    for i := len(res) - 1; i >= 0; i-- {
        out += strconv.Itoa(res[i])
    }
    return out
}
