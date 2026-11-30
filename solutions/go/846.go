// 846. A Hand of Straights
package sol

import "sort"

// 贪心：排序后，每次以剩余最小牌为基数 base，尝试各扣掉一张 base..base+W-1。
// 用多重集（值->剩余张数）实现，按升序处理每个仍有剩余的值。
func isNStraightHand(hand []int, W int) bool {
	if len(hand)%W != 0 {
		return false
	}
	sort.Ints(hand)
	cnt := map[int]int{}
	for _, v := range hand {
		cnt[v]++
	}
	for _, base := range hand {
		c := cnt[base]
		if c == 0 {
			continue
		}
		for k := 0; k < W; k++ {
			if cnt[base+k] < c {
				return false
			}
			cnt[base+k] -= c
		}
	}
	return true
}
