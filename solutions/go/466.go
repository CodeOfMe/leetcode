// 466. Count The Repetitions
package sol

// start 记录 s2_idx 在某个 s1_round 出现时对应的 s2_round。
// 当同一个 s2_idx 再次出现，说明找到了循环节，据此跳过完整周期。
func getMaxRepetitions(s1 string, n1 int, s2 string, n2 int) int {
    L1, L2 := len(s1), len(s2)
    // s2_idx 取值范围 [0, L2)，用数组模拟 Python 的 dict；-1 表示未记录
    startS1 := make([]int, L2)
    startS2 := make([]int, L2)
    for i := range startS1 {
        startS1[i] = -1
    }
    s1Round, s2Round, s2Idx := 0, 0, 0
    for s1Round < n1 {
        s1Round++
        for _, ch := range s1 {
            // 当前字符匹配则移动 s2_idx
            if byte(ch) == s2[s2Idx] {
                s2Idx++
                // 完整匹配一个 s2 字符串
                if s2Idx == L2 {
                    s2Round++
                    s2Idx = 0
                }
            }
        }
        // 之前已遇到过相同 s2_idx，找到循环节
        if startS1[s2Idx] != -1 {
            prevS1Round, prevS2Round := startS1[s2Idx], startS2[s2Idx]
            circleS1Round := s1Round - prevS1Round
            circleS2Round := s2Round - prevS2Round
            // 计算完整周期数量并加上剩余部分
            res := (n1-prevS1Round)/circleS1Round*circleS2Round
            leftS1Round := (n1-prevS1Round)%circleS1Round + prevS1Round
            for key := 0; key < L2; key++ {
                if startS1[key] == leftS1Round {
                    res += startS2[key]
                    break
                }
            }
            return res / n2
        } else {
            // 记录当前状态，供后续循环检查使用
            startS1[s2Idx] = s1Round
            startS2[s2Idx] = s2Round
        }
    }
    // 没有找到完整周期，直接计算结果
    return s2Round / n2
}
