// 105. Construct Binary Tree from Preorder and Inorder Traversal
package sol
type TreeNode struct {
    Val   int
    Left  *TreeNode
    Right *TreeNode
}

// 先序首元素为根，在中序里定位 ind，左子树 [lo,ind)，右子树 [ind+1,hi)
func buildTree(preorder []int, inorder []int) *TreeNode {
    preIdx := 0
    var build func(lo, hi int) *TreeNode
    build = func(lo, hi int) *TreeNode {
        if lo >= hi {
            return nil
        }
        val := preorder[preIdx]
        preIdx++
        ind := lo
        for inorder[ind] != val {
            ind++
        }
        root := &TreeNode{Val: val}
        root.Left = build(lo, ind)
        root.Right = build(ind+1, hi)
        return root
    }
    return build(0, len(inorder))
}
