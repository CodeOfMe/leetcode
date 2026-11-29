// 384. Shuffle an Array
package sol

import "math/rand"

// arr 用于后续操作，org 保存原始配置
type Solution struct {
    arr []int
    org []int
}

func SConstructor(nums []int) Solution {
    org := make([]int, len(nums))
    copy(org, nums)
    return Solution{arr: nums, org: org}
}

func (this *Solution) Reset() []int { // 恢复到原始配置
    copy(this.arr, this.org)
    return this.arr
}

func (this *Solution) Shuffle() []int { // Fisher-Yates 随机打乱
    for i := len(this.arr) - 1; i > 0; i-- {
        j := rand.Intn(i + 1)
        this.arr[i], this.arr[j] = this.arr[j], this.arr[i]
    }
    return this.arr
}
