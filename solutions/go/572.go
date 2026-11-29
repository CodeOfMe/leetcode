// 572. Subtree of Another Tree
package sol

import (
    "fmt"
    "strings"
)

type TreeNode struct {
    Val   int
    Left  *TreeNode
    Right *TreeNode
}

// traverse 递归生成表示当前树结构的字符串，空节点用 "^" 表示
func traverse572(node *TreeNode, out *strings.Builder) {
    if node == nil {
        out.WriteString("^")
        return
    }
    out.WriteString("$")
    fmt.Fprintf(out, "%d", node.Val)
    out.WriteString("?")
    traverse572(node.Left, out)
    out.WriteString("@")
    traverse572(node.Right, out)
}

// isSubtree 把两棵树序列化成字符串，再判断 t 是否为 s 的子串
func isSubtree(s *TreeNode, t *TreeNode) bool {
    var sbS, sbT strings.Builder
    traverse572(s, &sbS)
    traverse572(t, &sbT)
    return strings.Contains(sbS.String(), sbT.String())
}
