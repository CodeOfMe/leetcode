// 404. Sum of Left Leaves
package sol

type TreeNode struct {
    Val   int
    Left  *TreeNode
    Right *TreeNode
}

// 递归函数，用于遍历节点并累加左叶子节点值
func left(node *TreeNode, sm *int) {
    if node == nil {
        return
    }
    // 递归处理左子树
    left(node.Left, sm)
    // 检查当前节点的左子节点是否为叶节点
    if node.Left != nil && node.Left.Left == nil && node.Left.Right == nil {
        *sm += node.Left.Val
    }
    // 递归处理右子树
    left(node.Right, sm)
}

// 计算二叉树中所有左叶子节点的和
func sumOfLeftLeaves(root *TreeNode) int {
    sm := 0
    left(root, &sm)
    return sm
}
