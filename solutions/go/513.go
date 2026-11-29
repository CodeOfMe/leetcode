// 513. Find Bottom Left Tree Value
package sol

type TreeNode struct {
    Val   int
    Left  *TreeNode
    Right *TreeNode
}

// 逐层 BFS：每层第一个节点的值即该层最左值，最后一层的最左值即答案。
func findBottomLeftValue(root *TreeNode) int {
    bfs := []*TreeNode{root}
    left := root.Val
    for len(bfs) > 0 {
        left = bfs[0].Val // 当前层最左节点的值
        var next []*TreeNode
        for _, node := range bfs {
            if node.Left != nil {
                next = append(next, node.Left)
            }
            if node.Right != nil {
                next = append(next, node.Right)
            }
        }
        bfs = next
    }
    return left
}
