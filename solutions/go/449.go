// 449. Serialize and Deserialize BST
package sol

import (
    "strconv"
    "strings"
)

// TreeNode 二叉树节点
type TreeNode struct {
    Val   int
    Left  *TreeNode
    Right *TreeNode
}

// BSTCodec 序列化器（避免与 297 等的类型冲突，单独命名）
type BSTCodec struct{}

func (c *BSTCodec) ser(r *TreeNode, sb *strings.Builder) {
    if r == nil {
        return
    }
    sb.WriteString(strconv.Itoa(r.Val))
    sb.WriteByte(' ')
    c.ser(r.Left, sb)
    c.ser(r.Right, sb)
}

// Serialize 前序遍历，空格分隔；BST 的前序可唯一重建。
func (c *BSTCodec) Serialize(root *TreeNode) string {
    var sb strings.Builder
    c.ser(root, &sb)
    return sb.String()
}

func buildBST(a []int, i *int, upper int) *TreeNode {
    if *i >= len(a) || a[*i] > upper {
        return nil
    }
    v := a[*i]
    node := &TreeNode{Val: v}
    *i++
    node.Left = buildBST(a, i, v)
    node.Right = buildBST(a, i, upper)
    return node
}

// Deserialize 解析前序序列重建 BST。
func (c *BSTCodec) Deserialize(data string) *TreeNode {
    a := []int{}
    if strings.TrimSpace(data) != "" {
        for _, tok := range strings.Fields(data) {
            v, err := strconv.Atoi(tok)
            if err == nil {
                a = append(a, v)
            }
        }
    }
    idx := 0
    return buildBST(a, &idx, 2147483647)
}
