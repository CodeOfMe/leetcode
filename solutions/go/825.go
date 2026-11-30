// 825. Friends Of Appropriate Ages
package sol

// 统计年龄频次，枚举两个年龄段 A、B。
// 请求成立条件：B > 0.5*A + 7 且 B <= A（用整数 2*B > A+14 避免浮点）。
// A==B 时贡献 cnt[A]*(cnt[A]-1)，否则 cnt[A]*cnt[B]。
func numFriendRequests825(ages []int) int {
    cnt := make([]int, 121)
    for _, a := range ages {
        cnt[a]++
    }
    res := 0
    for A := 1; A <= 120; A++ {
        if cnt[A] == 0 {
            continue
        }
        for B := 1; B <= 120; B++ {
            if cnt[B] == 0 {
                continue
            }
            if 2*B <= A+14 || B > A {
                continue
            }
            if A == B {
                res += cnt[A] * (cnt[A] - 1)
            } else {
                res += cnt[A] * cnt[B]
            }
        }
    }
    return res
}
