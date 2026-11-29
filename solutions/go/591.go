// 591. Tag Value Validator
package sol

import "strings"

const cdataBegin591 = "![CDATA["
const cdataEnd591 = "]]>"

// collectTag 收集从索引 i 开始的标签内容；遇到 '>' 结束，ok=false 表示未遇到
func collectTag591(s string, i int) (string, bool) {
    j := i
    for ; j < len(s); j++ {
        if s[j] == '>' {
            break
        }
    }
    if j == len(s) {
        return "", false
    }
    return s[i+1 : j], true
}

// validTag 判断 tag 是否有效：长度 1..9 且仅含大写字母
func validTag591(tag string) bool {
    if len(tag) < 1 || len(tag) > 9 {
        return false
    }
    for _, c := range tag {
        if c < 'A' || c > 'Z' {
            return false
        }
    }
    return true
}

// isValid 判断给定字符串是否为有效的 HTML 标签格式
func isValid(s string) bool {
    // 检查输入格式
    if len(s) == 0 || s[0] != '<' {
        return false
    }

    tag, ok := collectTag591(s, 0)
    if !ok {
        return false
    }
    // 必须以 <tag> 开头、</tag> 结尾，且外层标签合法
    if !strings.HasPrefix(s, "<"+tag+">") || !strings.HasSuffix(s, "</"+tag+">") || !validTag591(tag) {
        return false
    }

    // 去除已验证的起始和结束标签（对齐 Python 的宽松切片：越界则为空串）
    start := len(tag) + 2
    stop := len(s) - (len(tag) + 3)
    if start < 0 {
        start = 0
    }
    if stop < 0 {
        stop = 0
    }
    if start < stop {
        s = s[start:stop]
    } else {
        s = ""
    }

    i := 0
    stack := []string{}
    for i < len(s) {
        if s[i] == '<' {
            tag, ok = collectTag591(s, i)
            if !ok {
                return false
            }
            if strings.HasPrefix(tag, cdataBegin591) {
                // 检查 CDATA 区段
                for i < len(s) && !strings.HasPrefix(s[i:], cdataEnd591) {
                    i++
                }
                if !strings.HasPrefix(s[i:], cdataEnd591) {
                    return false
                }
                i += 2
            } else if strings.HasPrefix(tag, "/") {
                // 检查结束标签
                tag = tag[1:]
                if !validTag591(tag) || len(stack) == 0 || stack[len(stack)-1] != tag {
                    return false
                }
                stack = stack[:len(stack)-1]
            } else {
                // 添加新的开始标签
                if !validTag591(tag) {
                    return false
                }
                stack = append(stack, tag)
            }
        }
        i++
    }
    // 栈为空表示所有标签都正确闭合
    return len(stack) == 0
}
