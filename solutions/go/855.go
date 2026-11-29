// 855. Exam Room
package sol

import "sort"

// ExamRoom 用有序切片维护已占座位（保持升序），seat 时线性扫描找最大间隔位置
type ExamRoom struct {
	seated []int
	n      int
}

// Constructor 初始化教室座位数量 n
func Constructor855(n int) *ExamRoom {
	return &ExamRoom{seated: []int{}, n: n - 1}
}

// Seat 选择一个最远距离的位置就座
func (this *ExamRoom) Seat() int {
	if len(this.seated) == 0 {
		this.seated = append(this.seated, 0)
		return 0
	}

	mx, ind := 0, 0
	// 遍历相邻已占座位，找中间空位的最大距离
	for i := 1; i < len(this.seated); i++ {
		l, r := this.seated[i-1], this.seated[i]
		if (r-l)/2 > mx {
			mx = (r - l) / 2
			ind = l + mx
		}
	}
	// 检查右端空位
	if this.seated[len(this.seated)-1] != this.n && this.n-this.seated[len(this.seated)-1] > mx {
		mx = this.n - this.seated[len(this.seated)-1]
		ind = this.n
	}
	// 检查左端空位
	if this.seated[0] >= mx {
		mx = this.seated[0]
		ind = 0
	}
	_ = mx
	// 插入并保持升序（等价于 Python 的 append + sort）
	pos := sort.SearchInts(this.seated, ind)
	this.seated = append(this.seated, 0)
	copy(this.seated[pos+1:], this.seated[pos:])
	this.seated[pos] = ind
	return ind
}

// Leave 离开座位，更新已占座位列表
func (this *ExamRoom) Leave(p int) {
	for i, v := range this.seated {
		if v == p {
			this.seated = append(this.seated[:i], this.seated[i+1:]...)
			return
		}
	}
}
