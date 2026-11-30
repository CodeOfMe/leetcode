// 385. Mini Parser
package sol

import "strconv"

// 单文件归档里自行定义最小 NestedInteger：children 存指针，天然共享引用。
type NestedInteger struct {
    num      int
    isInt    bool
    children []*NestedInteger
}

func newNestedInteger() *NestedInteger { return &NestedInteger{} }
func newNestedIntegerInt(i int) *NestedInteger { return &NestedInteger{num: i, isInt: true} }
func (n *NestedInteger) add(c *NestedInteger) { n.children = append(n.children, c) }

// 栈式解析：数字累加，逗号加到栈顶，'[' 压新元素并挂父，']' 弹出收尾。
func deserialize(s string) *NestedInteger {
    stack := []*NestedInteger{}
    num := ""
    var last *NestedInteger
    for i := 0; i < len(s); i++ {
        c := s[i]
        if (c >= '0' && c <= '9') || c == '-' {
            num += string(c)
        } else if c == ',' && len(num) > 0 {
            n, _ := strconv.Atoi(num)
            stack[len(stack)-1].add(newNestedIntegerInt(n))
            num = ""
        } else if c == '[' {
            elem := newNestedInteger()
            if len(stack) > 0 {
                stack[len(stack)-1].add(elem)
            }
            stack = append(stack, elem)
        } else if c == ']' {
            if len(num) > 0 {
                n, _ := strconv.Atoi(num)
                stack[len(stack)-1].add(newNestedIntegerInt(n))
                num = ""
            }
            last = stack[len(stack)-1]
            stack = stack[:len(stack)-1]
        }
    }
    if last != nil {
        return last
    }
    n, _ := strconv.Atoi(num)
    return newNestedIntegerInt(n)
}
