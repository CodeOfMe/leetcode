// 1224. Maximum Equal Frequency
package sol

import (
    "sort"
)

// maxEqualFreq 求满足"去掉最后一个元素后所有元素出现次数相同"的最长前缀长度。
// cnt 对应 Python 的 Counter(nums)，dic 对应 Counter(cnt.values())。
func maxEqualFreq(nums []int) int {
    cnt := map[int]int{}
    for _, x := range nums {
        cnt[x]++
    }
    dic := map[int]int{}
    for _, c := range cnt {
        dic[c]++
    }

    // okay 检查是否可以通过去掉最后一个元素使所有数字的出现次数相同，
    // 或者只剩一个出现次数为 1 的独特数字
    okay := func() bool {
        keys := make([]int, 0, len(dic))
        for k := range dic {
            keys = append(keys, k)
        }
        sort.Ints(keys)
        if len(keys) == 1 {
            if keys[0] == 1 || dic[keys[0]] == 1 {
                return true
            }
        }
        if len(keys) == 2 {
            c1, c2 := keys[0], keys[1]
            if (c2-c1 == 1 && dic[c2] == 1) || (c1 == 1 && dic[1] == 1) {
                return true
            }
        }
        return false
    }

    l := len(nums)
    // 从右往左逐个移除元素，第一个满足 okay() 的前缀长度即为答案
    for idx := len(nums) - 1; idx >= 0; idx-- {
        num := nums[idx]
        if okay() {
            return l
        }
        dic[cnt[num]]-- // dic[cnt[num]] -= 1
        if dic[cnt[num]] == 0 {
            delete(dic, cnt[num]) // 归零则 pop
        }
        cnt[num]--
        if cnt[num] > 0 {
            dic[cnt[num]]++
        }
        l--
        if okay() {
            return l
        }
    }
    return 0
}
