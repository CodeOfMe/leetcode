// 677. Map Sum Pairs
package sol

import "strings"

// 用一个 map 保存 key->val；sum 时遍历所有 key 比较前缀。
type MapSum struct {
    dic map[string]int
}

func Constructor() MapSum {
    return MapSum{dic: map[string]int{}}
}

func (this *MapSum) Insert(key string, val int) {
    this.dic[key] = val
}

func (this *MapSum) Sum(prefix string) int {
    sm := 0
    for k, v := range this.dic {
        if strings.HasPrefix(k, prefix) {
            sm += v
        }
    }
    return sm
}
