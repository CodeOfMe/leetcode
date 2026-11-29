// 843. Guess the Word
package sol

// Master 是 LeetCode 提供的交互接口，这里给出最小自洽定义以便单文件编译
type Master interface {
	Guess(word string) int
}

// matchCount 统计两个词相同位置相同字符的个数
func matchCount(a, b string) int {
	m := 0
	for i := 0; i < len(a) && i < len(b); i++ {
		if a[i] == b[i] {
			m++
		}
	}
	return m
}

// 每次选“与其它候选词完全不匹配次数最少”的词去猜，再按返回匹配数过滤候选词
func findSecretWord(wordlist []string, master Master) int {
	n := 0
	cand := append([]string{}, wordlist...)
	for n < 6 {
		// 统计每个候选词与其它候选词完全不匹配的次数（对应 permutations 有序对）
		cnt := map[string]int{}
		for _, w1 := range cand {
			for _, w2 := range cand {
				if w1 != w2 && matchCount(w1, w2) == 0 {
					cnt[w1]++
				}
			}
		}
		// 选不匹配次数最少的候选词作为猜测（取第一个最小，对应 Python min）
		guess := cand[0]
		best := cnt[guess]
		for _, w := range cand {
			if cnt[w] < best {
				best = cnt[w]
				guess = w
			}
		}
		n = master.Guess(guess)
		// 过滤：只保留与猜测词匹配数等于 n 的候选词
		next := []string{}
		for _, w := range cand {
			if matchCount(w, guess) == n {
				next = append(next, w)
			}
		}
		cand = next
	}
	return n
}
