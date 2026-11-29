// 902. Numbers At Most N Given Digit Set
package sol

import "strconv"

func ipow902(base, exp int) int {
	r := 1
	for i := 0; i < exp; i++ {
		r *= base
	}
	return r
}

func atMostNGivenDigitSet(D []string, N int) int {
	s := strconv.Itoa(N) // str(N)
	l := len(s)
	d := len(D)
	cnt := 0
	for i := 1; i < l; i++ { // 位数严格小于 N 的组合
		cnt += ipow902(d, i)
	}
	for i := 0; i < l; i++ {
		less := 0 // D 中比 s[i] 小的数字个数
		for _, x := range D {
			if x[0] < s[i] {
				less++
			}
		}
		cnt += less * ipow902(d, l-i-1) // 该位取更小数字
		inD := false
		for _, x := range D {
			if x[0] == s[i] {
				inD = true
			}
		}
		if !inD {
			break // 无法匹配则停止
		}
		if i == l-1 {
			cnt++ // 完全等于 N
		}
	}
	return cnt
}
