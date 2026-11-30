// 881. Boats to Rescue People
package sol

import "sort"

func numRescueBoats(people []int, limit int) int {
    // 排序后双指针配对
    sort.Ints(people)
    l, r, cnt := 0, len(people)-1, 0
    for l <= r {
        if l != r && people[l]+people[r] > limit {
            // 最轻与最重超限，重的单独一艘
            r--
        } else {
            l++
            r--
        }
        cnt++
    }
    return cnt
}
