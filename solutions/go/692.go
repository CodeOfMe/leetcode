// 692. Top K Frequent Words
package sol

import "sort"

func topKFrequent(words []string, k int) []string {
	cnt := map[string]int{}
	for _, w := range words {
		cnt[w]++
	}
	type wf struct {
		word string
		freq int
	}
	items := make([]wf, 0, len(cnt))
	for w, f := range cnt {
		items = append(items, wf{w, f})
	}
	// 频率降序、字典序升序
	sort.Slice(items, func(i, j int) bool {
		if items[i].freq != items[j].freq {
			return items[i].freq > items[j].freq
		}
		return items[i].word < items[j].word
	})
	res := make([]string, k)
	for i := 0; i < k; i++ {
		res[i] = items[i].word
	}
	return res
}
