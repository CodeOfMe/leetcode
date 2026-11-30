// 398. Random Pick Index
package sol

import "math/rand"

// RandomPickIndex 用字典存储每个数字及其出现过的下标集合，
// Pick 时从目标值对应的下标集合里随机选一个。
type RandomPickIndex struct {
    indexes map[int][]int
}

func Constructor(nums []int) RandomPickIndex {
    indexes := map[int][]int{}
    for i, num := range nums {
        indexes[num] = append(indexes[num], i) // 将当前下标加入对应数字的集合
    }
    return RandomPickIndex{indexes: indexes}
}

func (this *RandomPickIndex) Pick(target int) int {
    v := this.indexes[target]
    return v[rand.Intn(len(v))] // 从目标值的下标集合中随机选一个
}
