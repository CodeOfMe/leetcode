// 564. Find the Closest Palindrome
package sol

import "math"
import "strconv"
import "strings"

// buildPal 构造 start + reverse(start[:-1] 或 start) 形式的回文候选
func buildPal(start int64, K int) string {
	startStr := strconv.FormatInt(start, 10)
	out := startStr
	// 奇数长度去掉末位再镜像，偶数长度直接镜像整个前缀
	mirrorFrom := len(startStr)
	if K%2 == 1 {
		mirrorFrom = len(startStr) - 1
	}
	for i := mirrorFrom - 1; i >= 0; i-- {
		out += string(startStr[i])
	}
	return out
}

func pow10(k int) int64 {
	r := int64(1)
	for i := 0; i < k; i++ {
		r *= 10
	}
	return r
}

// 生成候选回文数：长度相同（由前缀 +/-1 构造）与长度 +/-1（10^k +/-1），
// 取与原数差最小者；差相同取更小的候选
func nearestPalindromic(S string) string {
	K := len(S)
	orig, _ := strconv.ParseInt(S, 10, 64)
	var candidates []string
	// 基本候选：10^(K-1) 与 10^K 各 +/-1
	for _, k := range []int{K - 1, K} {
		p := pow10(k)
		candidates = append(candidates, strconv.FormatInt(p-1, 10))
		candidates = append(candidates, strconv.FormatInt(p+1, 10))
	}
	// 前缀候选：前 (K+1)/2 位构成的整数 P，取 P-1, P, P+1 构造回文
	P, _ := strconv.ParseInt(S[:(K+1)/2], 10, 64)
	for _, start := range []int64{P - 1, P, P + 1} {
		candidates = append(candidates, buildPal(start, K))
	}

	ans := ""
	var ansVal, ansDelta int64
	for _, cand := range candidates {
		if cand == S {
			continue // 排除与原数相同
		}
		if strings.HasPrefix(cand, "00") {
			continue // 排除非法前导零
		}
		val, _ := strconv.ParseInt(cand, 10, 64)
		delta := val - orig
		if delta < 0 {
			delta = -delta
		}
		if ans == "" || delta < ansDelta || (delta == ansDelta && val < ansVal) {
			ans = cand
			ansVal = val
			ansDelta = delta
		}
	}
	_ = math.MaxInt64
	return ans
}
