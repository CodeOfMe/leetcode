// 732. My Calendar III
package sol

type timePair struct {
	first, second int
}

// MyCalendarThree 维护所有边界事件，求最大重叠次数。
type MyCalendarThree struct {
	times []timePair
}

// NewMyCalendarThree 初始化日历对象。
func NewMyCalendarThree() *MyCalendarThree {
	return &MyCalendarThree{times: []timePair{}}
}

// Book 为给定的 start 和 end 添加一个预订，返回当前最大重叠次数。
func (this *MyCalendarThree) Book(start int, end int) int {
	// 插入开始时间，权重为1（表示增加一个活动）
	this.times = insortPair(this.times, timePair{start, 1})
	// 插入结束时间，权重为-1（表示减少一个活动）
	this.times = insortPair(this.times, timePair{end, -1})

	res, cur := 0, 0
	for _, p := range this.times {
		cur += p.second       // 累加当前活动数
		if cur > res {
			res = cur // 更新最大重叠次数
		}
	}
	return res
}

// insortPair 按 (first, second) 升序插入到有序切片（等价 bisect.insort 元组比较）。
func insortPair(s []timePair, v timePair) []timePair {
	// 线性查找插入位置（保留元组序比较）
	pos := len(s)
	for i := 0; i < len(s); i++ {
		if lessPair(v, s[i]) {
			pos = i
			break
		}
	}
	s = append(s, timePair{})
	copy(s[pos+1:], s[pos:])
	s[pos] = v
	return s
}

func lessPair(a, b timePair) bool {
	if a.first != b.first {
		return a.first < b.first
	}
	return a.second < b.second
}
