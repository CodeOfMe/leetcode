// 402. Remove K Digits
package sol

import "strings"

// 单调栈：若还能删(k>0)且栈顶比当前数字大就弹出栈顶，保证结果尽量小。
func removeKdigits(num string, k int) string {
    out := []byte{}
    for i := 0; i < len(num); i++ {
        digit := num[i]
        for k > 0 && len(out) > 0 && out[len(out)-1] > digit {
            out = out[:len(out)-1]
            k--
        }
        out = append(out, digit)
    }
    // 若还有剩余 k，从末尾删掉
    if k > 0 {
        if k >= len(out) {
            out = out[:0]
        } else {
            out = out[:len(out)-k]
        }
    }
    // 去前导零，空则返回 "0"
    res := strings.TrimLeft(string(out), "0")
    if res == "" {
        return "0"
    }
    return res
}
