// 104. Maximum Depth of Binary Tree
package sol
type TreeNode struct {
    Val   int
    Left  *TreeNode
    Right *TreeNode
}

func depth(root *TreeNode, d int) int {
    if root == nil {
        return d
    }
    l := depth(root.Left, d+1)
    r := depth(root.Right, d+1)
    if l > r {
        return l
    }
    return r
}

func maxDepth(root *TreeNode) int {
    return depth(root, 0)
}
