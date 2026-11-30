// 632. Smallest Range Covering Elements from K Lists
package sol

// 反复在当前各子数组末尾元素里找最大/最小，记录最大值所在下标并弹出末尾，
// 某子数组弹空即返回 [L,R]。用 sz 记录每个子数组逻辑长度，忠实还原 Python。
func smallestRange(nums [][]int) []int {
    k := len(nums)
    sz := make([]int, k)
    for i := 0; i < k; i++ {
        sz[i] = len(nums[i])
    }
    L, R := 0, 0
    have := false
    for {
        mn, mx := nums[0][sz[0]-1], nums[0][sz[0]-1]
        ind := []int{0}
        for i := 1; i < k; i++ {
            v := nums[i][sz[i]-1]
            if v > mx {
                mx = v
                ind = []int{i}
            } else if v == mx {
                ind = append(ind, i)
            } else if v < mn {
                mn = v
            }
        }
        if !have || mx-mn <= R-L {
            L, R = mn, mx
            have = true
        }
        for _, j := range ind {
            sz[j]--
            if sz[j] == 0 {
                return []int{L, R}
            }
        }
    }
}
