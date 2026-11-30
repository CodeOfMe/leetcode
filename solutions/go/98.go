// 98. Validate Binary Search Tree
package sol

type TreeNode struct {
    Val   int
    Left  *TreeNode
    Right *TreeNode
}

// 验证节点值是否落在 [mn, mx] 闭区间内，并递归验证左右子树
func validate(node *TreeNode, mn, mx int64) bool {
    if node == nil {
        return true
    }
    v := int64(node.Val)
    if v < mn || v > mx {
        return false
    }
    return validate(node.Left, mn, v-1) && validate(node.Right, v+1, mx)
}

// 检查二叉树是否为有效二叉搜索树（用 int64 边界模拟 ±inf，避免 INT_MIN/INT_MAX 节点值误判）
func isValidBST(root *TreeNode) bool {
    return validate(root, -4294967296, 4294967296)
}
