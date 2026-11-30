// 111. Minimum Depth of Binary Tree
package sol

type TreeNode struct {
    Val   int
    Left  *TreeNode
    Right *TreeNode
}

// compute 递归计算节点子树的最小深度
func compute(node *TreeNode) int {
    if node == nil {
        return 0 // 空节点深度为 0
    }
    leftD := compute(node.Left)
    rightD := compute(node.Right)
    if node.Left != nil && node.Right != nil {
        // 左右孩子都不为空时，取较浅的那一个子树深度加 1
        if leftD < rightD {
            return leftD + 1
        }
        return rightD + 1
    }
    // 只有一个子节点或没有子节点时，返回非空子树深度加 1
    if leftD > rightD {
        return leftD + 1
    }
    return rightD + 1
}

// minDepth 计算二叉树的最小深度
func minDepth(root *TreeNode) int {
    return compute(root)
}
