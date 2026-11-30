// 823. Binary Trees With Factors
package sol

import "sort"

// 排序后 DP：trees[x] = 1 + sum(trees[f] * trees[x/f])，对每个能整除且商也在集合中的因子 f。
// 结果对 1e9+7 取模。
func numFactoredBinaryTrees823(arr []int) int {
    sort.Ints(arr)
    const MOD int64 = 1000000007
    n := len(arr)
    trees := make([]int64, n)
    index := map[int]int{}
    var res int64 = 0
    for i := 0; i < n; i++ {
        index[arr[i]] = i
    }
    for i := 0; i < n; i++ {
        num := int64(arr[i])
        cnt := int64(1)
        for j := 0; j < i; j++ {
            f := int64(arr[j])
            if num%f == 0 {
                other := num / f
                if pos, ok := index[int(other)]; ok && pos < i {
                    cnt = (cnt + trees[j]*trees[pos]) % MOD
                }
            }
        }
        trees[i] = cnt
        res = (res + cnt) % MOD
    }
    return int(res)
}
