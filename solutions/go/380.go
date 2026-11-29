// 380. Insert Delete GetRandom O(1)
package sol

import "math/rand"

// RandomizedSet 用 nums 存值、ind 记录值到下标；删除时用末尾元素覆盖目标
type RandomizedSet struct {
    nums []int
    ind  map[int]int
}

func Constructor() RandomizedSet {
    return RandomizedSet{nums: []int{}, ind: map[int]int{}}
}

func (this *RandomizedSet) Insert(val int) bool {
    if _, ok := this.ind[val]; ok {
        return false
    }
    this.nums = append(this.nums, val)
    this.ind[val] = len(this.nums) - 1
    return true
}

func (this *RandomizedSet) Remove(val int) bool {
    if _, ok := this.ind[val]; !ok {
        return false
    }
    ind, last := this.ind[val], this.nums[len(this.nums)-1]
    this.nums[ind] = last
    this.ind[last] = ind
    this.nums = this.nums[:len(this.nums)-1]
    delete(this.ind, val)
    return true
}

func (this *RandomizedSet) GetRandom() int {
    return this.nums[rand.Intn(len(this.nums))]
}
