// 606. Construct String from Binary Tree
package sol

import (
    "fmt"
)

type TreeNode struct {
    Val   int
    Left  *TreeNode
    Right *TreeNode
}

// 将二叉树转换为字符串表示形式。
// 忠实移植 Python 原解：右子树部分在原代码里带一个字面量 '.'。
func tree2str(t *TreeNode) string {
    if t == nil {
        return ""
    }

    // 树节点的值
    parent := fmt.Sprintf("%d", t.Val)

    // 左子树部分
    left := ""
    if t.Left != nil || t.Right != nil {
        left = "(" + tree2str(t.Left) + ")"
    }

    // 右子树部分（原 Python 里带一个字面量 '.'）
    right := ""
    if t.Right != nil {
        right = "(." + tree2str(t.Right) + ")"
    }

    // 返回完整的字符串表示形式
    return parent + left + right
}
