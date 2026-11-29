// 102. Binary Tree Level Order Traversal
package sol
type TreeNode struct {
    Val   int
    Left  *TreeNode
    Right *TreeNode
}

// 广度优先逐层遍历：q 为当前层节点，每层收集值后展开成下一层
func levelOrder(root *TreeNode) [][]int {
    res := [][]int{}
    q := []*TreeNode{}
    if root != nil {
        q = append(q, root)
    }
    for len(q) > 0 {
        vals := []int{}
        for _, node := range q {
            vals = append(vals, node.Val)
        }
        res = append(res, vals)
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
    return res
}
