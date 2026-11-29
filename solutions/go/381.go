// 381. Insert Delete GetRandom O(1) - Duplicates allowed
package sol

import "math/rand"

// arr 存所有元素（含重复），pos 记录每个值对应的下标集合
type RandomizedCollection struct {
    arr []int
    pos map[int]map[int]bool
}

func RCConstructor() RandomizedCollection {
    return RandomizedCollection{arr: []int{}, pos: map[int]map[int]bool{}}
}

func (this *RandomizedCollection) Insert(val int) bool {
    _, exists := this.pos[val]
    out := !exists // 插入前该值是否不存在
    this.arr = append(this.arr, val)
    if this.pos[val] == nil {
        this.pos[val] = map[int]bool{}
    }
    this.pos[val][len(this.arr)-1] = true // 更新位置字典
    return out
}

func (this *RandomizedCollection) Remove(val int) bool {
    if set, ok := this.pos[val]; ok && len(set) > 0 {
        if this.arr[len(this.arr)-1] != val {
            // x: val 的某个下标, y: 末尾元素
            y := this.arr[len(this.arr)-1]
            var x int
            for idx := range this.pos[val] {
                x = idx
                break
            }
            delete(this.pos[val], x)
            delete(this.pos[y], len(this.arr)-1)
            this.pos[y][x] = true
            this.arr[x] = y
        } else {
            delete(this.pos[val], len(this.arr)-1)
        }
        this.arr = this.arr[:len(this.arr)-1] // 移除末尾元素
        if len(this.pos[val]) == 0 {
            delete(this.pos, val)
        }
        return true
    }
    return false
}

func (this *RandomizedCollection) GetRandom() int {
    return this.arr[rand.Intn(len(this.arr))]
}
