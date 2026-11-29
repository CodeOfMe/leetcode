// 958. Check Completeness of a Binary Tree
package sol

type TreeNode958 struct {
    Val   int
    Left  *TreeNode958
    Right *TreeNode958
}

func isCompleteTree(root *TreeNode958) bool {
    // 层序遍历，遇到空节点后不应再出现非空节点
    q := []*TreeNode958{root}
    head := 0
    seenNull := false
    for head < len(q) {
        node := q[head]
        head++
        if node == nil {
            seenNull = true
            continue
        }
        if seenNull {
            return false // 空节点之后仍有非空节点
        }
        q = append(q, node.Left)
        q = append(q, node.Right)
    }
    return true
}
