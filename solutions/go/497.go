// 497. Random Point in Non-overlapping Rectangles
package sol

import "math/rand"

// ranges 为各矩形面积前缀和；pick 时随机取 t 定位矩形，再在矩形内随机取点。
type Solution struct {
    rects  [][]int
    ranges []int
    sm     int
}

func Constructor(rects [][]int) Solution {
    sm := 0
    ranges := []int{}
    for _, r := range rects {
        w := r[2] - r[0] + 1
        h := r[3] - r[1] + 1
        sm += w * h
        ranges = append(ranges, sm)
    }
    return Solution{rects, ranges, sm}
}

func (this *Solution) Pick() []int {
    t := rand.Intn(this.sm) + 1 // [1, total]
    idx := sortSearch(this.ranges, t)
    r := this.rects[idx]
    x1, y1, x2, y2 := r[0], r[1], r[2], r[3]
    x := x1 + rand.Intn(x2-x1+1)
    y := y1 + rand.Intn(y2-y1+1)
    return []int{x, y}
}

// 第一个 >= target 的下标
func sortSearch(a []int, target int) int {
    lo, hi := 0, len(a)-1
    for lo < hi {
        mid := lo + (hi-lo)/2
        if a[mid] >= target {
            hi = mid
        } else {
            lo = mid + 1
        }
    }
    return lo
}
