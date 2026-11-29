// 899. Orderly Queue
package sol

import "sort"

func orderlyQueue(S string, K int) string {
	if K > 1 { // K>1 可任意重排，排序即可
		b := []byte(S)
		sort.Slice(b, func(i, j int) bool { return b[i] < b[j] })
		return string(b)
	}
	// K==1：取所有旋转串最小值
	res := S
	for i := 1; i < len(S); i++ {
		rot := S[i:] + S[:i] // S[i:] + S[:i]
		if rot < res {
			res = rot
		}
	}
	return res
}
