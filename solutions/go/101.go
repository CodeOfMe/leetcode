// 101. Symmetric Tree
package sol
type TreeNode struct {
    Val   int
    Left  *TreeNode
    Right *TreeNode
}

// 检查两棵子树是否互为镜像
func isMirror(left *TreeNode, right *TreeNode) bool {
    if left == nil && right == nil {
        return true
    }
    if left == nil || right == nil {
        return false
    }
    if left.Val == right.Val {
        return isMirror(left.Left, right.Right) && isMirror(left.Right, right.Left)
    }
    return false
}

func isSymmetric(root *TreeNode) bool {
    if root == nil {
        return true // 空树是对称的
    }
    return isMirror(root.Left, root.Right)
}
