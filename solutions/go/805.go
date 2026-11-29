// 805. Split Array With Same Average
package sol

func splitArraySameAverage(a []int) bool {
	n := len(a)
	s := 0
	for _, v := range a {
		s += v
	}
	// not_found 记录某些 (target,k) 在某个起点 i 之后已确认无解，用于剪枝
	notFound := map[[2]int]int{}
	var find func(target, k, i int) bool
	find = func(target, k, i int) bool {
		if v, ok := notFound[[2]int{target, k}]; ok && v <= i {
			return false
		}
		if k == 0 {
			return target == 0
		}
		if k+i > n {
			return false
		}
		res := find(target-a[i], k-1, i+1) || find(target, k, i+1)
		if !res {
			key := [2]int{target, k}
			cur, ok := notFound[key]
			if !ok {
				cur = n
			}
			if i < cur {
				notFound[key] = i
			}
		}
		return res
	}
	// 枚举子集大小 i，只在 s*i 能被 n 整除时尝试，target 用整数 s*i/n
	for i := 1; i <= n/2; i++ {
		if s*i%n == 0 && find(s*i/n, i, 0) {
			return true
		}
	}
	return false
}
