// 483. Smallest Good Base
package sol

import (
	"math"
	"strconv"
)

func ipow(base, exp int64) int64 {
	var r int64 = 1
	for i := int64(0); i < exp; i++ {
		r *= base
	}
	return r
}

// 对 m 从 log2(n) 递减，k = floor(n^(1/m))，检查等比求和 (k^(m+1)-1)/(k-1) 是否等于 n
func smallestGoodBase(n string) string {
	N, _ := strconv.ParseInt(n, 10, 64)
	maxm := int(math.Log(float64(N)) / math.Log(2.0))
	for m := maxm; m >= 2; m-- {
		k := int64(math.Pow(float64(N), 1.0/float64(m)))
		if k < 2 {
			continue
		}
		// 校正浮点误差：尝试 k-1, k, k+1
		for kk := k - 1; kk <= k+1; kk++ {
			if kk < 2 {
				continue
			}
			num := ipow(kk, int64(m+1)) - 1
			den := kk - 1
			if den > 0 && num%den == 0 && num/den == N {
				return strconv.FormatInt(kk, 10)
			}
		}
	}
	return strconv.FormatInt(N-1, 10)
}
