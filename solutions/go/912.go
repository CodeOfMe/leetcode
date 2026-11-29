// 912. Sort an Array
package sol

import "math/rand"

// 随机选枢轴做三路快排，对应 Python 里 random.choice + lt/eq/gt 分治
func sortArray(nums []int) []int {
    qs(nums, 0, len(nums)-1)
    return nums
}

func qs(a []int, lo, hi int) {
    if lo >= hi {
        return
    }
    pivot := a[lo+rand.Intn(hi-lo+1)]
    l, i, g := lo, lo, hi
    for i <= g {
        switch {
        case a[i] < pivot:
            a[l], a[i] = a[i], a[l]
            l++
            i++
        case a[i] > pivot:
            a[g], a[i] = a[i], a[g]
            g--
        default:
            i++
        }
    }
    qs(a, lo, l-1)
    qs(a, g+1, hi)
}
