// 697. Degree of an Array
package sol

func findShortestSubArray(nums []int) int {
	cnt := map[int]int{}
	first := map[int]int{}
	last := map[int]int{}
	degree := 0
	for i, v := range nums {
		if _, ok := cnt[v]; !ok {
			first[v] = i
		}
		cnt[v]++
		last[v] = i
		if cnt[v] > degree {
			degree = cnt[v]
		}
	}
	best := len(nums)
	for v, c := range cnt {
		if c == degree {
			l := last[v] - first[v] + 1
			if l < best {
				best = l
			}
		}
	}
	return best
}
