// 528. Random Pick with Weight
package sol

import "math/rand"

// 保存权重前缀和对应区间，pickIndex 在 [1, sum] 内取随机数并二分定位区间。
type Solution struct {
	lo   []int
	hi   []int
	mn   int
	mx   int
}

func Constructor(w []int) Solution {
	sm := 0
	lo := []int{}
	hi := []int{}
	for _, weight := range w {
		lo = append(lo, sm)
		hi = append(hi, sm+weight)
		sm += weight
	}
	return Solution{lo: lo, hi: hi, mn: 1, mx: sm}
}

func (this *Solution) PickIndex() int {
	// random.randint(mn, mx) 闭区间
	num := rand.Intn(this.mx-this.mn+1) + this.mn
	l, r := 0, len(this.lo)-1
	for l <= r {
		mid := (l + r) / 2
		if this.hi[mid] < num {
			l = mid + 1
		} else if num <= this.lo[mid] {
			r = mid - 1
		} else {
			return mid
		}
	}
	return -1
}
