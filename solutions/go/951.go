// 951. Flip Equivalent Binary Trees
package sol

type TreeNode struct {
    Val   int
    Left  *TreeNode
    Right *TreeNode
}

func flipEquiv(root1 *TreeNode, root2 *TreeNode) bool {
    if root1 == nil || root2 == nil {
        return root1 == root2 // 同时为空才等价
    }
    // 左子节点不匹配（值不同或一方缺失）时翻转 root1 的左右子树
    if (root1.Left != nil && root2.Left != nil && root1.Left.Val != root2.Left.Val) ||
        (root1.Left == nil && root2.Left != nil) ||
        (root1.Left != nil && root2.Left == nil) {
        root1.Left, root1.Right = root1.Right, root1.Left
    }
    return root1.Val == root2.Val &&
        flipEquiv(root1.Left, root2.Left) &&
        flipEquiv(root1.Right, root2.Right)
}
