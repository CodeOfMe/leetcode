// 1238. Circular Permutation in Binary Representation
package sol

func circularPermutation(n int, start int) []int {
    // 通过格雷码公式 i ^ (i >> 1) 再与 start 异或，得到从 start 开始的循环排列
    size := 1 << n
    res := make([]int, size)
    for i := 0; i < size; i++ {
        res[i] = start ^ i ^ (i >> 1)
    }
    return res
}
