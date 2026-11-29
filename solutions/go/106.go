// 106. Construct Binary Tree from Inorder and Postorder Traversal
package sol
type TreeNode struct {
    Val   int
    Left  *TreeNode
    Right *TreeNode
}

// 后序末尾元素为根，在中序里定位 ind，先右子树 [ind+1,hi)，再左子树 [lo,ind)
func buildTree(inorder []int, postorder []int) *TreeNode {
    postIdx := len(postorder) - 1
    var build func(lo, hi int) *TreeNode
    build = func(lo, hi int) *TreeNode {
        if lo >= hi {
            return nil
        }
        val := postorder[postIdx]
        postIdx--
        ind := lo
        for inorder[ind] != val {
            ind++
        }
        root := &TreeNode{Val: val}
        root.Right = build(ind+1, hi)
        root.Left = build(lo, ind)
        return root
    }
    return build(0, len(inorder))
}
