// 409. Longest Palindrome
package sol

// 统计字符出现次数，偶数次全部计入，奇数次单独处理
func longestPalindrome(s string) int {
	cnt := map[byte]int{}
	for i := 0; i < len(s); i++ {
		cnt[s[i]]++
	}

	even := 0
	var oddBig []int
	oddSmall := 0
	for _, v := range cnt {
		if v%2 == 0 {
			even += v
		} else if v > 1 {
			oddBig = append(oddBig, v)
		} else {
			oddSmall++
		}
	}

	out := even
	if len(oddBig) == 1 {
		out += oddBig[0]
	} else {
		sum := 0
		for _, v := range oddBig {
			sum += v
		}
		out += sum - len(oddBig) + 1
		if oddSmall == 0 && len(oddBig) == 0 {
			out -= 1
		}
	}
	return out
}
