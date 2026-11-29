// 49. Group Anagrams
package sol

import "sort"

func groupAnagrams(strs []string) [][]string {
    // 用排序后的字符串作为分组键，与原 Python 的 ''.join(sorted(s)) 一致
    dic := map[string][]string{}
    for _, s := range strs {
        b := []byte(s)
        sort.Slice(b, func(i, j int) bool { return b[i] < b[j] })
        key := string(b)
        dic[key] = append(dic[key], s)
    }
    res := [][]string{}
    for _, grp := range dic {
        res = append(res, grp)
    }
    return res
}
