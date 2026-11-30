// 633. Sum of Square Numbers
package sol

import "math"

// 遍历 0..sqrt(c)，检查 c - i*i 是否为完全平方数（用整数平方根判断）
func judgeSquareSum(c int) bool {
    cc := int64(c)
    for i := int64(0); i*i <= cc; i++ {
        rem := cc - i*i
        s := int64(math.Sqrt(float64(rem)))
        for (s+1)*(s+1) <= rem {
            s++
        }
        for s*s > rem {
            s--
        }
        if s*s == rem {
            return true
        }
    }
    return false
}
