// 229. Majority Element II
package sol

// 摩尔投票法找出现次数超过 n/3 的元素（最多两个候选），再用 count 验证
func majorityElement(nums []int) []int {
    c1, c2, cnt1, cnt2 := 0, 1, 0, 0
    for _, num := range nums {
        if num == c1 {
            cnt1++
        } else if num == c2 {
            cnt2++
        } else if cnt1 == 0 {
            c1, cnt1 = num, 1
        } else if cnt2 == 0 {
            c2, cnt2 = num, 1
        } else {
            cnt1--
            cnt2--
        }
    }
    count := func(x int) int {
        c := 0
        for _, v := range nums {
            if v == x {
                c++
            }
        }
        return c
    }
    res := []int{}
    if count(c1) > len(nums)/3 {
        res = append(res, c1)
    }
    if count(c2) > len(nums)/3 {
        res = append(res, c2)
    }
    return res
}
