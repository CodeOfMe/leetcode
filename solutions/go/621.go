// 621. Task Scheduler
package sol

import "sort"

func leastInterval(tasks []byte, n int) int {
    // 统计每个任务出现的次数并排序
    freq := map[byte]int{}
    for _, t := range tasks {
        freq[t]++
    }
    cnt := make([]int, 0, len(freq))
    for _, v := range freq {
        cnt = append(cnt, v)
    }
    sort.Ints(cnt)

    // 计算最大频率的任务的数量，并计算初始空闲槽数
    idles := (cnt[len(cnt)-1] - 1) * n

    // 减去最小间隔中可以利用的最大空闲时间
    for i := 0; i < len(cnt)-1; i++ {
        m := cnt[i]
        if cnt[len(cnt)-1]-1 < m {
            m = cnt[len(cnt)-1] - 1
        }
        idles -= m
    }

    // 返回需要的空闲时间单位数量，考虑边界情况
    if idles > 0 {
        return idles + len(tasks)
    }
    return len(tasks)
}
