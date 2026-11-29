// 388. Longest Absolute File Path
package sol

import "strings"

// 按行处理，depth 为前导制表符数，pathlen[d] 记录深度 d 的路径长度
func lengthLongestPath(input string) int {
    maxlen := 0
    pathlen := map[int]int{0: 0} // key 深度 -> 路径长度
    for _, line := range strings.Split(input, "\n") {
        name := strings.TrimLeft(line, "\t")
        depth := len(line) - len(name) // 缩进程度
        if strings.Contains(name, ".") { // 文件
            if pathlen[depth]+len(name) > maxlen {
                maxlen = pathlen[depth] + len(name)
            }
        } else { // 目录，+1 为斜杠
            pathlen[depth+1] = pathlen[depth] + len(name) + 1
        }
    }
    return maxlen
}
