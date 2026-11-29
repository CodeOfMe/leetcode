// 911. Online Election
package sol

import "sort"

// TopVotedCandidate 预先算出每个投票时刻的胜者，查询时二分定位时刻。
type TopVotedCandidate struct {
	winners []int
	times   []int
}

func Constructor911(persons []int, times []int) *TopVotedCandidate {
	votes := map[int]int{}
	winner := 0
	winners := make([]int, len(times))
	for i, p := range persons {
		votes[p]++
		if votes[p] >= votes[winner] {
			winner = p
		}
		winners[i] = winner
	}
	return &TopVotedCandidate{winners, times}
}

func (this *TopVotedCandidate) Q(t int) int {
	// 等价于 bisect.bisect(times, t) - 1
	idx := sort.SearchInts(this.times, t+1) - 1
	return this.winners[idx]
}
