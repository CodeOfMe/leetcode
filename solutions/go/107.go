// 107. Binary Tree Level Order Traversal II
package sol
type TreeNode struct {
    Val   int
    Left  *TreeNode
    Right *TreeNode
}

// 广度优先逐层收集每层节点值，最后逆序返回（从底到顶）
func levelOrderBottom(root *TreeNode) [][]int {
    levels := [][]int{}
    q := []*TreeNode{}
    if root != nil {
        q = append(q, root)
    }
    for len(q) > 0 {
        vals := []int{}
        for _, node := range q {
            vals = append(vals, node.Val)
        }
        levels = append(levels, vals)
        nq := []*TreeNode{}
        for _, node := range q {
            if node.Left != nil {
                nq = append(nq, node.Left)
            }
            if node.Right != nil {
                nq = append(nq, node.Right)
            }
        }
        q = nq
    }
    // 逆序
    for a, b := 0, len(levels)-1; a < b; a, b = a+1, b-1 {
        levels[a], levels[b] = levels[b], levels[a]
    }
    return levels
}
