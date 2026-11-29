// 893. Groups of Special-Equivalent Strings
package sol

import "sort"

func numSpecialEquivGroups(A []string) int {
	seen := map[string]bool{}
	for _, s := range A {
		var even, odd []byte
		for i := 0; i < len(s); i += 2 {
			even = append(even, s[i]) // 偶数位
		}
		for i := 1; i < len(s); i += 2 {
			odd = append(odd, s[i]) // 奇数位
		}
		sort.Slice(even, func(a, b int) bool { return even[a] < even[b] })
		sort.Slice(odd, func(a, b int) bool { return odd[a] < odd[b] })
		seen[string(even)+string(odd)] = true
	}
	return len(seen)
}
