// 556. Next Greater Element III
package sol

import "math"
import "sort"
import "strconv"

// 用十进制各位数字做下一个排列：找到可交换位置后排序后缀，得到更大的数
func nextGreaterElement(n int) int {
	arr := []byte(strconv.Itoa(n)) // 将整数转换为字节序列
	length := len(arr)
	// 从右向左遍历，找到第一个满足 arr[l] < arr[r] 的位置 l
	for l := length - 2; l >= 0; l-- {
		r := length - 1
		for l < r && arr[r] <= arr[l] {
			r-- // 右边不大于左边的就左移 r
		}
		if l != r {
			// 交换 l 与 r，并对 l 之后的部分升序排序
			arr[l], arr[r] = arr[r], arr[l]
			sort.Slice(arr[l+1:], func(i, j int) bool { return arr[l+1+i] < arr[l+1+j] })
			// 转回整数并检查 32 位溢出
			num, _ := strconv.ParseInt(string(arr), 10, 64)
			if num >= math.MinInt32 && num <= math.MaxInt32 {
				return int(num)
			}
			return -1
		}
	}
	return -1 // 没有更大的数
}
