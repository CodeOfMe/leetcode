// 623. Add One Row to Tree
package sol

type TreeNode struct {
    Val   int
    Left  *TreeNode
    Right *TreeNode
}

func addOneRow(root *TreeNode, v int, d int) *TreeNode {
    // 初始化队列和深度计数器
    q := []*TreeNode{root}
    depth := 1

    // 遍历至目标插入行的父节点所在的层级
    for depth != d {
        var nq []*TreeNode
        for _, node := range q {
            if node.Left != nil {
                nq = append(nq, node.Left)
            }
            if node.Right != nil {
                nq = append(nq, node.Right)
            }
        }
        q = nq
        depth++
    }

    // 当插入行不在根节点时，创建新节点并连接到原树
    if d != 1 {
        for _, node := range q {
            oldLeft, oldRight := node.Left, node.Right
            node.Left = &TreeNode{Val: v, Left: oldLeft}
            node.Right = &TreeNode{Val: v, Right: oldRight}
        }
        return root
    }
    // 当插入行为根节点所在的行时，创建新根节点并连接原树
    first := &TreeNode{Val: v, Left: root}
    return first
}
