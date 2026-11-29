// 1189. Maximum Number of Balloons
package sol

// 统计各关键字符出现次数，除以 "balloon" 中对应字符数量，取最小值
func maxNumberOfBalloons(text string) int {
    cnt := [26]int{}
    for _, c := range text {
        cnt[c-'a']++
    }
    // "ballo" 对应 'b','a','l','o' 在 "balloon" 中的次数：1,1,2,2
    res := cnt['b'-'a']
    if cnt['a'-'a'] < res {
        res = cnt['a'-'a']
    }
    if cnt['l'-'a']/2 < res {
        res = cnt['l'-'a'] / 2
    }
    if cnt['o'-'a']/2 < res {
        res = cnt['o'-'a'] / 2
    }
    if cnt['n'-'a'] < res {
        res = cnt['n'-'a']
    }
    return res
}
