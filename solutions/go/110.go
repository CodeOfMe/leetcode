// 110. Balanced Binary Tree
package sol

type TreeNode struct {
    Val   int
    Left  *TreeNode
    Right *TreeNode
}

// computeHeight 计算节点高度，返回 -1 表示子树不平衡
func computeHeight(node *TreeNode) int {
    if node == nil {
        return 0 // 空节点高度为 0
    }
    leftH := computeHeight(node.Left)
    rightH := computeHeight(node.Right)
    diff := leftH - rightH
    if diff < 0 {
        diff = -diff
    }
    // 任一子树不平衡或左右高度差大于 1，返回 -1
    if leftH == -1 || rightH == -1 || diff > 1 {
        return -1
    }
    return max(leftH, rightH) + 1
}

// isBalanced 高度结果不为 -1 即平衡
func isBalanced(root *TreeNode) bool {
    return computeHeight(root) != -1
}
