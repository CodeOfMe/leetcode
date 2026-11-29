// 986. Interval List Intersections
package sol

// Interval 区间类型
type Interval struct {
    Start int
    End   int
}

func intervalIntersection(A []Interval, B []Interval) []Interval {
    res := []Interval{}
    i, j := 0, 0
    // 双指针遍历两个有序区间列表
    for i < len(A) && j < len(B) {
        s := A[i].Start
        if B[j].Start > s {
            s = B[j].Start
        }
        e := A[i].End
        if B[j].End < e {
            e = B[j].End
        }
        if s <= e { // 有交集才加入
            res = append(res, Interval{Start: s, End: e})
        }
        // 谁的右端点小谁后移；相等时两个都后移
        if A[i].End < B[j].End {
            i++
        } else if A[i].End == B[j].End {
            i++
            j++
        } else {
            j++
        }
    }
    return res
}
