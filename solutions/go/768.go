// 768. Max Chunks To Make Sorted II
package sol

// 忠实还原 Python 思路（原 py 里 check 数组未声明，这里补上）：
// check[i][0] = 以 i 结尾的前缀最大值；check[i][1] = 以 i 之后开始的子数组最小值（不含 arr[i]）。
// 当 check[i][0] <= check[i][1] 时，i 处可以切一刀，统计可分块数。
func maxChunksToSorted(arr []int) int {
	n := len(arr)
	preMax := make([]int, n)
	sufMin := make([]int, n)

	mx := 0
	for i := 0; i < n; i++ {
		if arr[i] > mx {
			mx = arr[i]
		}
		preMax[i] = mx // 以 i 结尾的子数组最大值
	}

	mn := 1000000000
	for i := n - 1; i >= 0; i-- {
		sufMin[i] = mn // 以 i 之后开始的子数组最小值（不含 arr[i]）
		if arr[i] < mn {
			mn = arr[i]
		}
	}

	res := 0
	for i := 0; i < n; i++ {
		if preMax[i] <= sufMin[i] {
			res += 1
		}
	}
	return res
}
