// 658. Find K Closest Elements
package sol

import "sort"

// 找到插入位置后向两侧扩展，比较与 x 的距离选出 k 个最近元素
func findClosestElements(arr []int, k int, x int) []int {
    n := len(arr)
    ind := sort.SearchInts(arr, x) // bisect_left

    if ind > 0 && ind < n && x-arr[ind-1] < arr[ind]-x {
        ind--
    }

    l, r := ind, ind+1
    for t := 0; t < k-1; t++ {
        if r >= n || (l > 0 && x-arr[l-1] <= arr[r]-x) {
            l--
        } else {
            r++
        }
    }
    return arr[l:r]
}
