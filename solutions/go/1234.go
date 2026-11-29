// 1234. Balanced String
package sol

func idx1234(c byte) int {
    switch c {
    case 'Q':
        return 0
    case 'W':
        return 1
    case 'E':
        return 2
    }
    return 3
}

func balancedString(s string) int {
    n := len(s)
    total := [4]int{}
    for i := 0; i < n; i++ {
        total[idx1234(s[i])]++
    }
    cnt := [4]int{}
    for c := 0; c < 4; c++ {
        v := total[c] - n/4
        if v > 0 {
            cnt[c] = v
        }
    }
    res, i := n, 0
    for j := 0; j < n; j++ {
        cnt[idx1234(s[j])]--
        for i < n && cnt[idx1234(s[i])] < 0 {
            cnt[idx1234(s[i])]++
            i++
        }
        if cnt[0] <= 0 && cnt[1] <= 0 && cnt[2] <= 0 && cnt[3] <= 0 && j-i+1 < res {
            res = j - i + 1
        }
    }
    return res
}
