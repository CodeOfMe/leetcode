// 136. Single Number
package sol

// 用 map 做 toggle：没有则加入，再次出现则删除，最后剩下的键就是只出现一次的数
func singleNumber(nums []int) int {
    countMap := map[int]bool{}
    for _, num := range nums {
        if _, ok := countMap[num]; !ok {
            countMap[num] = true
        } else {
            delete(countMap, num)
        }
    }
    for k := range countMap {
        return k
    }
    return 0
}
