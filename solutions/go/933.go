// 933. Number of Recent Calls
package sol

// RecentCounter 用队列保存最近 3000ms 内的时间戳。
type RecentCounter struct {
	q []int
}

func Constructor933() RecentCounter {
	return RecentCounter{}
}

func (this *RecentCounter) Ping(t int) int {
	this.q = append(this.q, t)
	for len(this.q) > 0 && this.q[0] < t-3000 {
		this.q = this.q[1:]
	}
	return len(this.q)
}
