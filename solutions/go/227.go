// 227. Basic Calculator II
package sol

// 注：python3/227.py 原文件存在运行时错误（num 未初始化等），
// 这里按其结构意图忠实移植：栈保存数字，* / 立即结算，最后对栈求和。
func calculate(s string) int {
    st := []int{}
    var num int64 = 0
    op := byte('+') // 上一个运算符
    for i := 0; i <= len(s); i++ {
        var c byte = '+'
        if i < len(s) {
            c = s[i]
        }
        if c >= '0' && c <= '9' {
            num = num*10 + int64(c-'0')
        } else if c != ' ' {
            // 用上一个运算符把 num 压栈（* / 立即结算）
            switch op {
            case '+':
                st = append(st, int(num))
            case '-':
                st = append(st, int(-num))
            case '*':
                st[len(st)-1] = int(int64(st[len(st)-1]) * num)
            default:
                st[len(st)-1] = int(int64(st[len(st)-1]) / num) // 整除向零截断
            }
            num = 0
            op = c
        }
    }
    sum := 0
    for _, v := range st {
        sum += v
    }
    return sum
}
