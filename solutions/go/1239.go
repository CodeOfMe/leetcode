// 1239. Maximum Length of a Concatenation of String with Unique Characters
package sol

// toMask 把字符串编码成 26 位掩码；若自身含重复字符则返回 ok=false
// （对应 Python 里 filter 掉 len(x) != len(set(x)) 的字符串）
func toMask(s string) (mask int, length int, ok bool) {
    m := 0
    for i := 0; i < len(s); i++ {
        bit := 1 << (s[i] - 'a')
        if m&bit != 0 {
            return 0, 0, false
        }
        m |= bit
        length++
    }
    return m, length, true
}

func maxLength(arr []string) int {
    // 初始化队列，包含空字符串（用掩码 + 长度表示）
    masks := []int{0}
    lens := []int{0}

    for _, b := range arr {
        bmask, blen, ok := toMask(b)
        if !ok {
            continue // 过滤掉含重复字符的字符串
        }
        // bfs += [a + b for a in bfs if not set(a) & set(b)]
        cur := len(masks)
        for j := 0; j < cur; j++ {
            if masks[j]&bmask != 0 {
                continue // 字符集合有交集则不能拼接
            }
            masks = append(masks, masks[j]|bmask)
            lens = append(lens, lens[j]+blen)
        }
    }

    // 返回最长字符串的长度
    res := 0
    for _, l := range lens {
        if l > res {
            res = l
        }
    }
    return res
}
