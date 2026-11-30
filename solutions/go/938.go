// 938. Range Sum of BST
package sol

// TreeNode 二叉树节点，按 LeetCode Go 签名最小定义。
type TreeNode struct {
    Val   int
    Left  *TreeNode
    Right *TreeNode
}

func rangeSumBST(root *TreeNode, low int, high int) int {
    // 中序递归：命中范围就累加节点值，否则两边继续
    if root == nil {
        return 0
    }
    l := rangeSumBST(root.Left, low, high)
    r := rangeSumBST(root.Right, low, high)
    if low <= root.Val && root.Val <= high {
        return l + r + root.Val
    }
    return l + r
}
