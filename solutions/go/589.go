// 589. N-ary Tree Preorder Traversal
package sol

type Node struct {
    Val      int
    Children []*Node
}

// preorder 用队列做前序遍历：每次取出队首，依次把子节点插到队首
func preorder(root *Node) []int {
    ret := []int{}
    if root == nil {
        return ret
    }
    q := []*Node{root}
    for len(q) > 0 {
        node := q[0]
        q = q[1:]
        ret = append(ret, node.Val)
        // 把 children 逆序放到队首，保证从左到右弹出
        for i := len(node.Children) - 1; i >= 0; i-- {
            q = append([]*Node{node.Children[i]}, q...)
        }
    }
    return ret
}
