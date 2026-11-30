// 352. Data Stream as Disjoint Intervals
package sol

// SummaryRanges 忠实还原 Python 版：维护排序的 starts/ends（首尾放哨兵对应 ±inf），
// 外加 used 集合去重。addNum 用二分定位插入位置并按相邻关系合并区间。
type SummaryRanges struct {
	starts []int
	ends   []int
	used   map[int]bool
}

func Constructor() SummaryRanges {
	return SummaryRanges{
		starts: []int{INT_MIN, INT_MAX},
		ends:   []int{INT_MIN, INT_MAX},
		used:   map[int]bool{},
	}
}

const (
	INT_MIN = -2147483648
	INT_MAX = 2147483647
)

// bisectLeft 返回 starts 中第一个 >= val 的下标
func bisectLeft(a []int, val int) int {
	lo, hi := 0, len(a)
	for lo < hi {
		m := (lo + hi) / 2
		if a[m] < val {
			lo = m + 1
		} else {
			hi = m
		}
	}
	return lo
}

func (this *SummaryRanges) AddNum(val int) {
	if this.used[val] {
		return
	}
	this.used[val] = true
	i := bisectLeft(this.starts, val) - 1
	switch {
	case this.ends[i]+1 == val && val+1 == this.starts[i+1]:
		// val 填补两个区间之间的间隙，合并
		this.starts = append(this.starts[:i+1], this.starts[i+2:]...)
		this.ends = append(this.ends[:i], this.ends[i+1:]...)
	case this.ends[i]+1 == val:
		this.ends[i]++ // 紧邻当前区间结束点
	case this.starts[i+1] == val+1:
		this.starts[i+1]-- // 紧邻下一个区间起始点
	case val > this.ends[i]:
		// 独立新区间，插入到 i+1
		this.starts = append(this.starts, 0)
		copy(this.starts[i+2:], this.starts[i+1:])
		this.starts[i+1] = val
		this.ends = append(this.ends, 0)
		copy(this.ends[i+2:], this.ends[i+1:])
		this.ends[i+1] = val
	}
}

func (this *SummaryRanges) GetIntervals() [][]int {
	res := [][]int{}
	for i := 1; i+1 < len(this.starts); i++ { // 去掉首尾哨兵
		res = append(res, []int{this.starts[i], this.ends[i]})
	}
	return res
}
