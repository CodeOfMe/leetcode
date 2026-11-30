// 811. Subdomain Visit Count
package sol

import "strconv"
import "strings"

// 统计每个域名及其所有父域的访问量，返回 "count domain" 字符串数组。
func subdomainVisits(cpdomains []string) []string {
    counter := map[string]int64{}
    for _, cpdomain := range cpdomains {
        // 空格分隔访问量与域名
        sp := strings.IndexByte(cpdomain, ' ')
        count, _ := strconv.ParseInt(cpdomain[:sp], 10, 64)
        // 域名按点切分成各段
        domains := strings.Split(cpdomain[sp+1:], ".")
        // 从第 i 段拼到末尾，作为一个域名累加
        for i := range domains {
            key := strings.Join(domains[i:], ".")
            counter[key] += count
        }
    }
    res := make([]string, 0, len(counter))
    for k, v := range counter {
        res = append(res, strconv.FormatInt(v, 10)+" "+k)
    }
    return res
}
