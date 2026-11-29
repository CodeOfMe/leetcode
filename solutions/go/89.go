// 89. Gray Code
package sol

// 生成 n 位格雷码序列：镜像反射法，逐位把已有序列逆序后加上对应 2 的幂
func grayCode(n int) []int {
    results := []int{0} // 起点为 0

    for i := 0; i < n; i++ {
        // 对当前序列逆序，并加上当前位的 2 的幂后追加
        add := 1 << uint(i)
        length := len(results)
        for j := length - 1; j >= 0; j-- {
            results = append(results, results[j]+add)
        }
    }

    return results
}
