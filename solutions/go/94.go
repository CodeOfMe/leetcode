// 94. Binary Tree Inorder Traversal
package sol

type TreeNode struct {
    Val   int
    Left  *TreeNode
    Right *TreeNode
}

func inorderTraversal(root *TreeNode) []int {
    var out []int
    var st []*TreeNode
    cur := root
    for cur != nil || len(st) > 0 {
        for cur != nil {
            st = append(st, cur)
            cur = cur.Left
        }
        top := st[len(st)-1]
        st = st[:len(st)-1]
        out = append(out, top.Val)
        cur = top.Right
    }
    return out
}
