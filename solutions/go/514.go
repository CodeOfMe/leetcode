// 514. Freedom Trail
package sol

// 旋转环与键的最小步骤问题。
// indexDict[c] 记录字符 c 在环中的所有位置；dp[i] 记录到达环上位置 i 的最小步骤数。
// 环上两位置 i,j 的距离取顺时针/逆时针的较小者。
func findRotateSteps(ring string, key string) int {
    n := len(ring)
    indexDict := map[byte][]int{}
    for i := 0; i < n; i++ {
        indexDict[ring[i]] = append(indexDict[ring[i]], i)
    }

    dp := make([]int, n)
    // 初始化：key 首字符在环中所有位置，初始步数为最小旋转 +1（按下按钮）
    for _, i := range indexDict[key[0]] {
        d := i
        if n-i < d {
            d = n - i
        }
        dp[i] = d + 1
    }

    // 遍历 key 的其余字符，更新 dp
    for k := 1; k < len(key); k++ {
        c := key[k]
        pre := c // 忠实还原 Python：pre = c，源位置集合与目标相同
        for _, i := range indexDict[c] {
            best := -1
            for _, j := range indexDict[pre] {
                var dist int
                if i >= j {
                    dist = i - j
                    if n+j-i < dist {
                        dist = n + j - i
                    }
                } else {
                    dist = j - i
                    if n+i-j < dist {
                        dist = n + i - j
                    }
                }
                cand := dp[j] + dist
                if best == -1 || cand < best {
                    best = cand
                }
            }
            dp[i] = best + 1
        }
    }

    // 结果：key 末字符对应位置的最小 dp
    res := -1
    for _, i := range indexDict[key[len(key)-1]] {
        if res == -1 || dp[i] < res {
            res = dp[i]
        }
    }
    return res
}
