// 609. Duplicate File in System
package sol

import (
    "strings"
)

// 查找重复文件：用哈希表把相同内容的文件路径归到一起，返回长度>1的组。
func findDuplicate(paths []string) [][]string {
    dic := map[string][]string{}   // content -> 完整路径列表
    for _, path := range paths {
        // 分割路径字符串：root 是根目录，其余是文件名(内容)
        parts := strings.Split(path, " ")
        root := parts[0]
        for _, file := range parts[1:] {
            // 拆分文件名和内容： name(content)
            paren := strings.Index(file, "(")
            name := file[:paren]
            content := file[paren+1:]
            content = strings.TrimSuffix(content, ")")   // 去除尾部 ')'
            dic[content] = append(dic[content], root+"/"+name)
        }
    }
    res := [][]string{}
    for _, v := range dic {
        if len(v) > 1 {
            res = append(res, v)   // 返回所有重复文件列表
        }
    }
    return res
}
