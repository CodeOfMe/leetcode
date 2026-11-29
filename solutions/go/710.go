// 710. Random Pick with Blacklist (忠实还原 Python 顺序挑选逻辑)
package sol

type Solution struct {
	forbidden map[int]bool
	used      map[int]bool
	n         int
	cur       int
}

func Constructor(N int, blacklist []int) Solution {
	forbidden := map[int]bool{}
	for _, v := range blacklist {
		forbidden[v] = true
	}
	return Solution{forbidden: forbidden, used: map[int]bool{}, n: N, cur: 0}
}

func (s *Solution) Pick() int {
	for s.forbidden[s.cur] {
		s.cur++ // 跳过禁止数字
	}
	var num int
	if s.cur < s.n {
		num = s.cur
		s.cur++
	} else {
		for k := range s.used {
			num = k // 取已用集合之一
			break
		}
		delete(s.used, num)
	}
	s.used[num] = true // 加入已用集合
	return num
}
