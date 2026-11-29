// 1146. Snapshot Array
package sol

import "sort"

// SnapshotArray 每个位置存一串 (时间戳, 值)，按时间戳递增。
type SnapshotArray struct {
	s   int
	arr [][][2]int
}

// NewSnapshotArray 初始化，每个位置初始 [0,0]。
func NewSnapshotArray(length int) *SnapshotArray {
	arr := make([][][2]int, length)
	for i := 0; i < length; i++ {
		arr[i] = [][2]int{{0, 0}}
	}
	return &SnapshotArray{s: 0, arr: arr}
}

func (this *SnapshotArray) Set(index int, val int) {
	c := this.arr[index]
	if this.s == c[len(c)-1][0] {
		c[len(c)-1][1] = val // 同时间戳则更新
	} else {
		this.arr[index] = append(c, [2]int{this.s, val})
	}
}

func (this *SnapshotArray) Snap() int {
	this.s++
	return this.s - 1
}

func (this *SnapshotArray) Get(index int, snapId int) int {
	c := this.arr[index]
	// bisect_left(c, snapId)：第一个时间戳 >= snapId 的位置
	i := sort.Search(len(c), func(k int) bool { return c[k][0] >= snapId })
	if i < len(c) && c[i][0] > snapId {
		i-- // 实际值在前一个位置
	}
	return c[i][1]
}
