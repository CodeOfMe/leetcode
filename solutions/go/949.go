// 949. Largest Time for Given Digits
package sol

import "fmt"

func largestTimeFromDigits(arr []int) string {
    // 枚举 4 个数字的全部排列，取合法最大时间
    h, m := -1, -1
    for a := 0; a < 4; a++ {
        for b := 0; b < 4; b++ {
            if b == a {
                continue
            }
            for c := 0; c < 4; c++ {
                if c == a || c == b {
                    continue
                }
                d := 6 - a - b - c
                hh := arr[a]*10 + arr[b]
                mm := arr[c]*10 + arr[d]
                if hh <= 23 && mm <= 59 && (hh > h || (hh == h && mm > m)) {
                    h, m = hh, mm
                }
            }
        }
    }
    if h < 0 {
        return "" // 无合法时间
    }
    return fmt.Sprintf("%02d:%02d", h, m)
}
