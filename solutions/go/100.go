// 100. Same Tree
package sol
type TreeNode struct {
    Val   int
    Left  *TreeNode
    Right *TreeNode
}

// 递归比较两棵树的每个节点
func isSameTree(p *TreeNode, q *TreeNode) bool {
    if p == nil && q == nil {
        return true
    }
    if p != nil && q != nil {
        return p.Val == q.Val &&
            isSameTree(p.Left, q.Left) &&
            isSameTree(p.Right, q.Right)
    }
    return false
}
