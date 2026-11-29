// 473. Matchsticks to Square
package sol

import "sort"

type sol473 struct {
	nums []int
	l    int
	used []bool
}

// DFS：index 当前下标，edge 当前边剩余，count 还需完成的边数
func (s *sol473) dfs(index, edge, count int) bool {
	for i := index; i < len(s.nums); i++ {
		if s.used[i] || edge-s.nums[i] < 0 {
			continue
		}
		s.used[i] = true // 对应 Python 的 used | {i}
		ok := false
		if edge-s.nums[i] > 0 && s.dfs(i+1, edge-s.nums[i], count) {
			ok = true
		} else if (edge-s.nums[i] == 0 && (count > 0 && s.dfs(1, s.l, count-1))) || count == 0 {
			// 还原 Python 优先级：(A and B) or (not count)
			ok = true
		}
		if ok {
			return true
		}
		s.used[i] = false // 回溯
	}
	return false
}

func makesquare(nums []int) bool {
	sm := 0
	for _, v := range nums {
		sm += v
	}
	if len(nums) < 4 || sm%4 != 0 {
		return false
	}
	l := sm / 4
	sort.Sort(sort.Reverse(sort.IntSlice(nums))) // 降序，便于剪枝
	if nums[0] > l {
		return false
	}
	s := &sol473{nums: nums, l: l, used: make([]bool, len(nums))}
	s.used[0] = true
	a := nums[0] == l && s.dfs(1, l, 1)
	return a || s.dfs(1, l-nums[0], 2)
}
