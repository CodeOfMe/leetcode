// 998. Maximum Binary Tree II
package sol

// TreeNode definition for a binary tree node.
type TreeNode struct {
    Val   int
    Left  *TreeNode
    Right *TreeNode
}

// 沿右子树下降：若新值更大或到达空位，把原节点作为新节点左孩子挂上，
// 通过 parent 修正父节点指针。
func helper(root *TreeNode, val int, parent *TreeNode) *TreeNode {
    if root == nil || val > root.Val {
        node := &TreeNode{Val: val, Left: root}
        if parent != nil {
            if parent.Right == root {
                parent.Right = node
            } else {
                parent.Left = node
            }
        }
        return node
    }
    root.Right = helper(root.Right, val, root)
    return root
}

func insertIntoMaxTree(root *TreeNode, val int) *TreeNode {
    return helper(root, val, nil)
}
