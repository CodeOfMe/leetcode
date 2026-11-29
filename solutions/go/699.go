// 699. Falling Squares
package sol

import "sort"

// 维护按左边界有序的位置数组 pos 与对应高度数组 height，用二分定位覆盖区间
func fallingSquares(positions [][]int) []int {
	pos := []int{0}
	height := []int{0}
	res := []int{}
	maxH := 0

	for _, p := range positions {
		left, side := p[0], p[1]
		i := sort.SearchInts(pos, left+1)                 // bisect_right(pos, left)
		j := sort.SearchInts(pos, left+side)              // bisect_left(pos, left+side)
		high := 0
		if i-1 < j {
			for a := i - 1; a < j; a++ {
				if height[a] > high {
					high = height[a]
				}
			}
		}
		high += side

		lastH := height[j-1]
		// pos[i:j] = [left, left+side]
		tailPos := append([]int{}, pos[j:]...)
		pos = append(pos[:i], left, left+side)
		pos = append(pos, tailPos...)
		// height[i:j] = [high, lastH]
		tailH := append([]int{}, height[j:]...)
		height = append(height[:i], high, lastH)
		height = append(height, tailH...)

		if high > maxH {
			maxH = high
		}
		res = append(res, maxH)
	}
	return res
}
