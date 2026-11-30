// 347. Top K Frequent Elements
package sol

import "sort"

// topKFrequent 忠实还原 Python 里 Counter(nums).most_common(k)：
// 统计频率后按频率降序取前 k 个。
func topKFrequent(nums []int, k int) []int {
	cnt := map[int]int{}
	for _, x := range nums {
		cnt[x]++
	}
	type entry struct {
		key, c int
	}
	v := make([]entry, 0, len(cnt))
	for key, c := range cnt {
		v = append(v, entry{key, c})
	}
	sort.SliceStable(v, func(i, j int) bool {
		return v[i].c > v[j].c // 频率降序
	})
	res := make([]int, 0, k)
	for i := 0; i < k && i < len(v); i++ {
		res = append(res, v[i].key)
	}
	return res
}
