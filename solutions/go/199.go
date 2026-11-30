// 199. Binary Tree Right Side View
package sol

type TreeNode struct {
    Val   int
    Left  *TreeNode
    Right *TreeNode
}

// 右视图：逐层 BFS，每层取最后一个非空节点的值
func rightSideView(root *TreeNode) []int {
    var res []int
    q := []*TreeNode{root}
    anyNonNull := func(v []*TreeNode) bool {
        for _, p := range v {
            if p != nil {
                return true
            }
        }
        return false
    }
    for anyNonNull(q) {
        res = append(res, q[len(q)-1].Val) // 当前层最右节点
        var nq []*TreeNode
        for _, node := range q {
            if node == nil {
                continue
            }
            if node.Left != nil {
                nq = append(nq, node.Left)
            }
            if node.Right != nil {
                nq = append(nq, node.Right)
            }
        }
        q = nq
    }
    if res == nil {
        res = []int{}
    }
    return res
}
