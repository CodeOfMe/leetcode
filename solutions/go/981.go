// 981. Time Based Key-Value Store
package sol

import "sort"

// TimeMap 每个 key 对应两个平行切片：times 存递增时间戳，values 存对应值。
type TimeMap struct {
    times  map[string][]int
    values map[string][]string
}

func Constructor981() TimeMap {
    return TimeMap{times: map[string][]int{}, values: map[string][]string{}}
}

func (this *TimeMap) Set(key string, value string, timestamp int) {
    this.times[key] = append(this.times[key], timestamp)
    this.values[key] = append(this.values[key], value)
}

func (this *TimeMap) Get(key string, timestamp int) string {
    ts := this.times[key]
    // 找第一个 > timestamp 的位置，前一个即 <= timestamp
    i := sort.SearchInts(ts, timestamp+1)
    if i > 0 {
        return this.values[key][i-1]
    }
    return ""
}
