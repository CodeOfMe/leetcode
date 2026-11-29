// 1123. Lowest Common Ancestor of Deepest Leaves
package sol

// Definition for a binary tree node.
type TreeNode struct {
    Val   int
    Left  *TreeNode
    Right *TreeNode
}

// lcaDeepestLeaves 后序返回 (子树深度, 该深度最深叶子的最近公共祖先)。
func lcaDeepestLeaves(root *TreeNode) *TreeNode {
    // helper 返回子树最大深度及对应最近公共祖先
    var helper func(node *TreeNode) (int, *TreeNode)
    helper = func(node *TreeNode) (int, *TreeNode) {
        if node == nil {
            return 0, nil
        }
        d1, lca1 := helper(node.Left)
        d2, lca2 := helper(node.Right)

        var lca *TreeNode
        if d1 > d2 {
            lca = lca1
        } else if d1 < d2 {
            lca = lca2
        } else {
            lca = node
        }
        maxd := d1
        if d2 > maxd {
            maxd = d2
        }
        return maxd + 1, lca
    }

    _, lca := helper(root)
    return lca
}
