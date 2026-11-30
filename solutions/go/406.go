// 406. Queue Reconstruction by Height
package sol

import "sort"

// 重建队列：按身高降序、k 升序排序后，逐个把人放到第 (k+1) 个空位（或与本人同高）
func reconstructQueue(people [][]int) [][]int {
    n := len(people)
    // 用 {0,0} 表示空位（身高为正整数），与 Python 里的 0 占位一致
    arr := make([][]int, n)
    for i := range arr {
        arr[i] = []int{0, 0}
    }

    // 首先按高度降序排序，如果高度相同则按 k 升序排序
    sort.Slice(people, func(i, j int) bool {
        if people[i][0] != people[j][0] {
            return people[i][0] > people[j][0]
        }
        return people[i][1] < people[j][1]
    })

    for _, p := range people {
        h, k := p[0], p[1]
        cnt := 0
        // 找到合适的位置插入当前人
        for i := 0; i < n; i++ {
            if arr[i][0] == 0 || arr[i][0] == h {
                cnt++
                if cnt == k+1 {
                    arr[i] = []int{h, k}
                }
            }
        }
    }
    return arr
}
