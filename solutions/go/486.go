// 486. Predict the Winner
package sol

type sol486 struct {
	nums []int
}

// DFS 模拟游戏：l/r 边界，p1/p2 得分，turn 是否为玩家1回合
func (s *sol486) dfs(l, r, p1, p2 int, turn bool) bool {
	if l > r {
		return p1 >= p2
	}
	if turn {
		// 玩家1回合：选左或右，任一能赢即可
		return s.dfs(l+1, r, p1+s.nums[l], p2, false) || s.dfs(l, r-1, p1+s.nums[r], p2, false)
	}
	// 玩家2回合：必须保证玩家1不能赢
	return s.dfs(l+1, r, p1, p2+s.nums[l], true) && s.dfs(l, r-1, p1, p2+s.nums[r], true)
}

func PredictTheWinner(nums []int) bool {
	s := &sol486{nums: nums}
	return s.dfs(0, len(nums)-1, 0, 0, true)
}
