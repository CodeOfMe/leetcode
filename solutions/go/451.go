// 451. Sort Characters By Frequency
package sol

import "sort"

// 统计每个字符频率，按频率降序重排
func frequencySort(s string) string {
	cnt := map[byte]int{}
	for i := 0; i < len(s); i++ {
		cnt[s[i]]++
	}
	keys := make([]byte, 0, len(cnt))
	for k := range cnt {
		keys = append(keys, k)
	}
	sort.Slice(keys, func(i, j int) bool { return cnt[keys[i]] > cnt[keys[j]] })
	res := make([]byte, 0, len(s))
	for _, k := range keys {
		for c := 0; c < cnt[k]; c++ {
			res = append(res, k)
		}
	}
	return string(res)
}
