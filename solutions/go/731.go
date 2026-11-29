// 731. My Calendar II
package sol

type pair struct {
	first, second int
}

// MyCalendarTwo 类用于管理两个重叠区间，实现日程安排功能。
// 支持双重预订的时间段管理。
type MyCalendarTwo struct {
	overlaps []pair
	calendar []pair
}

// NewMyCalendarTwo 初始化时创建空的重叠区间列表和日程安排列表。
func NewMyCalendarTwo() *MyCalendarTwo {
	return &MyCalendarTwo{
		overlaps: []pair{},
		calendar: []pair{},
	}
}

// Book 预约一个新时间段，并检查是否存在与其他已预订时间段的重叠。
// 若存在重叠，则将重叠部分添加到重叠区间列表中；否则将其添加到日程安排列表中。
func (this *MyCalendarTwo) Book(start int, end int) bool {
	for _, p := range this.overlaps {
		if start < p.second && end > p.first { // 检查是否有新的重叠
			return false
		}
	}

	for _, p := range this.calendar {
		if start < p.second && end > p.first { // 确认新预定是否与现有日程有冲突
			// 记录重叠区间
			this.overlaps = append(this.overlaps, pair{max(start, p.first), min(end, p.second)})
		}
	}

	// 添加新的日程安排
	this.calendar = append(this.calendar, pair{start, end})
	return true
}

func max(a, b int) int {
	if a > b {
		return a
	}
	return b
}

func min(a, b int) int {
	if a < b {
		return a
	}
	return b
}
