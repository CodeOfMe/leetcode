// 590. N-ary Tree Postorder Traversal
package sol

type Node struct {
    Val      int
    Children []*Node
}

// postorder 用栈做后序遍历：根->子节点入栈，最后整体反转得到后序
func postorder(root *Node) []int {
    ret := []int{}
    if root == nil {
        return ret
    }
    stack := []*Node{root}
    for len(stack) > 0 {
        node := stack[len(stack)-1]
        stack = stack[:len(stack)-1]
        ret = append(ret, node.Val)
        // 正序压栈，弹出时即为逆序
        for _, child := range node.Children {
            if child != nil {
                stack = append(stack, child)
            }
        }
    }
    // 整体反转得到后序
    for i, j := 0, len(ret)-1; i < j; i, j = i+1, j-1 {
        ret[i], ret[j] = ret[j], ret[i]
    }
    return ret
}
