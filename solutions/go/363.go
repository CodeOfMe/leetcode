// 363. 矩形区域不超过 K 的最大数值和
package sol

// 列压缩成一维 + 前缀和 + 有序数组插入二分，忠实还原 Python 的 bisect 思路
func maxSumSubmatrix(matrix [][]int, k int) int {
	const INF = int64(1) << 60
	rows, cols := len(matrix), len(matrix[0])
	mxTotal := -INF
	for l := 0; l < cols; l++ {
		dp := make([]int64, rows)
		for r := l; r < cols; r++ {
			for i := 0; i < rows; i++ {
				dp[i] += int64(matrix[i][r])
			}
			// sums 为已排序的前缀和；INF 作哨兵，等价 Python 的 +inf
			sums := []int64{INF}
			cur := int64(0)
			mx := -INF
			for i := 0; i < rows; i++ {
				// 把 cur 插入有序数组
				p := len(sums)
				sums = append(sums, 0)
				for p > 0 && sums[p-1] > cur {
					sums[p] = sums[p-1]
					p--
				}
				sums[p] = cur
				cur += dp[i]
				target := cur - int64(k)
				lo, hi := 0, len(sums)
				for lo < hi {
					m := (lo + hi) / 2
					if sums[m] < target {
						lo = m + 1
					} else {
						hi = m
					}
				}
				cand := -INF
				if sums[lo] != INF {
					cand = cur - sums[lo]
				}
				if cand > mx {
					mx = cand
				}
			}
			if mx > mxTotal {
				mxTotal = mx
			}
		}
	}
	return int(mxTotal)
}
