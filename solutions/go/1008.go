// 1008. Construct Binary Search Tree from Preorder Traversal
package sol

type TreeNode struct {
    Val   int
    Left  *TreeNode
    Right *TreeNode
}

// bstFromPreorder 用栈维护当前父节点链，O(n) 先序构建 BST。
func bstFromPreorder(preorder []int) *TreeNode {
    root := &TreeNode{Val: preorder[0]}
    stack := []*TreeNode{root}
    for _, value := range preorder[1:] {
        if value < stack[len(stack)-1].Val {
            node := &TreeNode{Val: value}
            stack[len(stack)-1].Left = node
            stack = append(stack, node)
        } else {
            var last *TreeNode
            for len(stack) > 0 && stack[len(stack)-1].Val < value {
                last = stack[len(stack)-1]
                stack = stack[:len(stack)-1]
            }
            node := &TreeNode{Val: value}
            last.Right = node
            stack = append(stack, node)
        }
    }
    return root
}
