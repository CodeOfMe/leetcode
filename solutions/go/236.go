// 236. Lowest Common Ancestor of a Binary Tree
package sol

type TreeNode struct {
    Val   int
    Left  *TreeNode
    Right *TreeNode
}

// 普通二叉树：DFS 建立父指针表，再走 p 的祖先链求交
func lowestCommonAncestor(root, p, q *TreeNode) *TreeNode {
    parent := map[*TreeNode]*TreeNode{root: nil} // 记录每个节点的父节点
    stack := []*TreeNode{root}                   // 用栈做深度优先搜索
    for {
        if _, ok := parent[p]; ok {
            if _, ok := parent[q]; ok {
                break
            }
        }
        node := stack[len(stack)-1]
        stack = stack[:len(stack)-1]
        if node.Left != nil {
            parent[node.Left] = node
            stack = append(stack, node.Left)
        }
        if node.Right != nil {
            parent[node.Right] = node
            stack = append(stack, node.Right)
        }
    }

    ancestors := map[*TreeNode]bool{} // 记录 p 的所有祖先
    for p != nil {
        ancestors[p] = true
        p = parent[p]
    }
    for !ancestors[q] { // 沿 q 的父链上溯求交
        q = parent[q]
    }
    return q
}
