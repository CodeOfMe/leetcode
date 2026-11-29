// 350. Intersection of three arrays (忠实移植 python3/350.py)
// Python 用 Counter 求三对多重集交集 (1&2)+(2&3)+(1&3) 拼接
package sol

// pairwise 计算 A 与 B 的多重集交集（每个元素出现 min(countA,countB) 次），追加到 out
func pairwise350(A, B []int, out *[]int) {
    cnt := map[int]int{}
    for _, x := range A {
        cnt[x]++
    }
    for _, x := range B {
        if cnt[x] > 0 {
            *out = append(*out, x)
            cnt[x]--
        }
    }
}

func intersect(nums1 []int, nums2 []int, nums3 []int) []int {
    res := []int{}
    pairwise350(nums1, nums2, &res)
    pairwise350(nums2, nums3, &res)
    pairwise350(nums1, nums3, &res)
    return res
}
