// 922. Sort Array By Parity II
package sol

func sortArrayByParityII(A []int) []int {
	// 分离出偶数和奇数列表
	even := []int{}
	odd := []int{}
	for _, a := range A {
		if a%2 == 0 {
			even = append(even, a)
		} else {
			odd = append(odd, a)
		}
	}
	res := make([]int, len(A))
	// 索引偶取偶数、索引奇取奇数，均从末尾弹出（对齐 Python pop()）
	for i := range A {
		if i%2 == 0 {
			res[i] = even[len(even)-1]
			even = even[:len(even)-1]
		} else {
			res[i] = odd[len(odd)-1]
			odd = odd[:len(odd)-1]
		}
	}
	return res
}
