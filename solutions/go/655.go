// 655. Print Binary Tree
package sol

import "fmt"

type TreeNode struct {
    Val   int
    Left  *TreeNode
    Right *TreeNode
}

// traverse 计算列数（宽度），Python 里命名为 height
func traverse(node *TreeNode) int {
    if node == nil {
        return 0
    }
    l := traverse(node.Left)
    r := traverse(node.Right)
    if l > r {
        return l*2 + 1
    }
    return r*2 + 1
}

type tn struct {
    node *TreeNode
    pos  int
}

// 栈按层推进，节点位置用 padding 折半推导。
func printTree(root *TreeNode) [][]string {
    if root == nil {
        return [][]string{}
    }
    width := traverse(root)
    res := [][]string{}
    stack := []tn{{root, width / 2}}
    padding := width / 2
    for len(stack) > 0 {
        out := make([]string, width)
        var tmp []tn
        padding = padding / 2
        for _, it := range stack {
            out[it.pos] = fmt.Sprintf("%d", it.node.Val)
            if it.node.Left != nil {
                tmp = append(tmp, tn{it.node.Left, it.pos - padding - 1})
            }
            if it.node.Right != nil {
                tmp = append(tmp, tn{it.node.Right, it.pos + padding + 1})
            }
        }
        res = append(res, out)
        stack = tmp
    }
    return res
}
