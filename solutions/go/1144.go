// 1144. Make Array Zigzag By Movement
package sol

func movesToMakeZigzag(N []int) int {
    n := len(N)
    moves := make([]int, n) // 每个元素变成 zigzag 所需移动次数
    for i := 0; i < n; i++ {
        mn := 1 << 30 // 左右邻居的最小值
        if i-1 >= 0 && N[i-1] < mn {
            mn = N[i-1]
        }
        if i+1 < n && N[i+1] < mn {
            mn = N[i+1]
        }
        v := N[i] - mn + 1
        if v > 0 {
            moves[i] = v
        }
    }
    even, odd := 0, 0 // 偶数位之和 / 奇数位之和
    for i := 0; i < n; i++ {
        if i%2 == 0 {
            even += moves[i]
        } else {
            odd += moves[i]
        }
    }
    if even < odd {
        return even
    }
    return odd
}
