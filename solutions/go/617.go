// 617. Merge Two Binary Trees
package sol

type TreeNode struct {
    Val   int
    Left  *TreeNode
    Right *TreeNode
}

// 合并两棵二叉树，将它们的节点值相加。
func mergeTrees(t1 *TreeNode, t2 *TreeNode) *TreeNode {
    if t1 != nil && t2 != nil {
        // 创建新的根节点，值为两棵树根节点值之和
        root := &TreeNode{Val: t1.Val + t2.Val}
        // 递归合并左子树和右子树
        root.Left = mergeTrees(t1.Left, t2.Left)
        root.Right = mergeTrees(t1.Right, t2.Right)
        return root
    }
    // 至少一棵为空，返回非空的那棵（都为空则返回 nil）
    if t1 != nil {
        return t1
    }
    return t2
}
