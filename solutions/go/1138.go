// 1138. Alphabet Board Path
package sol

import "strings"

func alphabetBoardPath(target string) string {
    x, y := 0, 0 // 当前位置坐标
    var sb strings.Builder
    for _, ch := range target {
        idx := int(ch - 'a')
        xx, yy := idx/5, idx%5 // 目标坐标
        // 先左/上再下/右，避免 'z' 处越界
        if yy < y {
            sb.WriteString(strings.Repeat("L", y-yy)) // 左移
        }
        if xx > x {
            sb.WriteString(strings.Repeat("D", xx-x)) // 下移
        }
        if xx < x {
            sb.WriteString(strings.Repeat("U", x-xx)) // 上移
        }
        if yy > y {
            sb.WriteString(strings.Repeat("R", yy-y)) // 右移
        }
        sb.WriteString("!") // 到达目标
        x, y = xx, yy
    }
    return sb.String()
}
