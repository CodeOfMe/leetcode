// 1227. Airplane Seat Assignment Probability
package sol

import "math"

// nthPersonGetsNthSeat 返回 0.5 与 1/n 的较大者。
// 当 n 增大时 1/n 趋近 0，因此结果接近 0.5。
func nthPersonGetsNthSeat(n int) float64 {
    return math.Max(0.5, 1.0/float64(n))
}
