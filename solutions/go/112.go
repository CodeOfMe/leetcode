// 112. Path Sum
package sol

type TreeNode struct {
    Val   int
    Left  *TreeNode
    Right *TreeNode
}

// hasPathSum 是否存在根到叶子的路径，其节点值之和等于 targetSum
func hasPathSum(root *TreeNode, targetSum int) bool {
    if root == nil {
        return false // 根为空返回 false
    }
    targetSum -= root.Val // 减去当前节点值
    // 到达叶子且剩余为 0，找到符合条件路径
    if root.Left == nil && root.Right == nil && targetSum == 0 {
        return true
    }
    return hasPathSum(root.Left, targetSum) || hasPathSum(root.Right, targetSum)
}
