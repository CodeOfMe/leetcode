// 715. Range Module
package sol

import "sort"

type RangeModule struct {
	X []int // 存储成对的边界标记点
}

func Constructor() RangeModule {
	return RangeModule{X: []int{}}
}

// bl 相当于 bisect_left，br 相当于 bisect_right
func bl(x []int, v int) int { return sort.SearchInts(x, v) }
func br(x []int, v int) int {
	i := 0
	for i < len(x) && x[i] <= v {
		i++
	}
	return i
}

// addRange 添加范围 [left, right)
func (r *RangeModule) AddRange(left int, right int) {
	i, j := bl(r.X, left), br(r.X, right)
	add := []int{}
	if i%2 == 0 {
		add = append(add, left)
	}
	if j%2 == 0 {
		add = append(add, right)
	}
	r.X = append(append(append([]int{}, r.X[:i]...), add...), r.X[j:]...)
}

// queryRange 查询 [left, right) 是否全部被覆盖
func (r *RangeModule) QueryRange(left int, right int) bool {
	i, j := br(r.X, left), bl(r.X, right)
	return i == j && i%2 == 1
}

// removeRange 移除范围 [left, right)
func (r *RangeModule) RemoveRange(left int, right int) {
	i, j := bl(r.X, left), br(r.X, right)
	add := []int{}
	if i%2 == 1 {
		add = append(add, left)
	}
	if j%2 == 1 {
		add = append(add, right)
	}
	r.X = append(append(append([]int{}, r.X[:i]...), add...), r.X[j:]...)
}
