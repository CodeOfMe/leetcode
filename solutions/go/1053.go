// 1053. Previous Permutation With One Swap
package sol

import "sort"

type pair struct{ v, idx int }

// prevPermOpt1 从右往左扫描，维护 (值,下标) 有序表。插入 (A[i],i) 后若前面有元素，
// 其值必严格小于 A[i]（等值下标更大排后面），交换并结束。
func prevPermOpt1(A []int) []int {
	var pre []pair
	for i := len(A) - 1; i >= 0; i-- {
		p := pair{A[i], i}
		// 二分找插入位置（等值时下标小的在前，等价 insort_left）
		pos := sort.Search(len(pre), func(k int) bool {
			if pre[k].v != p.v {
				return pre[k].v >= p.v
			}
			return pre[k].idx >= p.idx
		})
		pre = append(pre, pair{})
		copy(pre[pos+1:], pre[pos:])
		pre[pos] = p
		if pos > 0 {
			j := pre[pos-1].idx
			A[i], A[j] = A[j], A[i]
			break
		}
	}
	return A
}
