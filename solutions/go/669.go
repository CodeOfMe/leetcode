// 669. Trim a Binary Search Tree
package sol

type TreeNode struct {
    Val   int
    Left  *TreeNode
    Right *TreeNode
}

// trimBST 修剪二叉搜索树，使所有节点的值位于 [L, R] 之间
func trimBST(root *TreeNode, L int, R int) *TreeNode {
    if root == nil {
        return nil
    }
    // 递归处理左子树和右子树
    root.Left = trimBST(root.Left, L, R)
    root.Right = trimBST(root.Right, L, R)

    // 如果当前节点值不在 [L, R] 范围内，返回其符合条件的子节点
    if root.Val > R || root.Val < L {
        if root.Left != nil {
            return root.Left
        }
        return root.Right
    }
    return root
}
