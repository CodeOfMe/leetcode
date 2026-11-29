// 1054. Distant Barcodes
package sol

import "sort"

// rearrangeBarcodes 统计频次，按 (频次,值) 升序展开 ref；偶数位从尾部（高频）取，再奇数位。
func rearrangeBarcodes(barcodes []int) []int {
	freq := map[int]int{}
	for _, b := range barcodes {
		freq[b]++
	}
	type item struct{ cnt, val int }
	items := []item{}
	for v, c := range freq {
		items = append(items, item{c, v})
	}
	sort.Slice(items, func(i, j int) bool {
		if items[i].cnt != items[j].cnt {
			return items[i].cnt < items[j].cnt
		}
		return items[i].val < items[j].val
	})

	ref := []int{}
	for _, it := range items {
		for t := 0; t < it.cnt; t++ {
			ref = append(ref, it.val)
		}
	}
	pos := len(ref) - 1
	for i := 0; i < len(barcodes); i += 2 {
		barcodes[i] = ref[pos]
		pos--
	}
	for i := 1; i < len(barcodes); i += 2 {
		barcodes[i] = ref[pos]
		pos--
	}
	return barcodes
}
