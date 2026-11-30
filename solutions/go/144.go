// 144. Binary Tree Preorder Traversal
package sol

type TreeNode struct {
    Val   int
    Left  *TreeNode
    Right *TreeNode
}

// 忠实移植 Python 的队列法：res 始终维护成先序顺序，q 为当前层待展开节点。
// 对每个 node，把右孩子插到 res 中 node 之后，再把左孩子插到 node 之后，
// 于是 res 变成 node, left, right 的先序排列；tmp 收集下一层节点。
func indexOfNode(a []*TreeNode, node *TreeNode) int {
    for i, p := range a {
        if p == node {
            return i
        }
    }
    return -1
}

func insertAt(a []*TreeNode, pos int, node *TreeNode) []*TreeNode {
    a = append(a, nil)
    copy(a[pos+1:], a[pos:])
    a[pos] = node
    return a
}

func preorderTraversal(root *TreeNode) []int {
    res := []*TreeNode{root}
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
        var tmp []*TreeNode
        for _, node := range q {
            if node == nil {
                continue
            }
            if node.Right != nil {
                res = insertAt(res, indexOfNode(res, node)+1, node.Right)
                tmp = append(tmp, node.Right) // tmp.append
            }
            if node.Left != nil {
                res = insertAt(res, indexOfNode(res, node)+1, node.Left)
                // tmp.insert(-1, left)：插到最后一个元素之前；空则等价于追加
                if len(tmp) > 0 {
                    tmp = insertAt(tmp, len(tmp)-1, node.Left)
                } else {
                    tmp = append(tmp, node.Left)
                }
            }
        }
        q = tmp
    }
    out := []int{}
    for _, p := range res { // 过滤掉 None
        if p != nil {
            out = append(out, p.Val)
        }
    }
    return out
}
