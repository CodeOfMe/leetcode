// 173. Binary Search Tree Iterator
package sol

type TreeNode struct {
    Val   int
    Left  *TreeNode
    Right *TreeNode
}

// BSTIterator 用栈维护中序遍历：栈里始终保存一路向左的路径
type BSTIterator struct {
    stk []*TreeNode
}

// pushAll 将当前节点及其所有左子节点压栈
func (it *BSTIterator) pushAll(node *TreeNode) {
    for node != nil {
        it.stk = append(it.stk, node)
        node = node.Left
    }
}

func Constructor(root *TreeNode) BSTIterator {
    it := BSTIterator{}
    it.pushAll(root)
    return it
}

// Next 弹出栈顶即为下一个最小值，再把它的右子树压栈
func (it *BSTIterator) Next() int {
    top := it.stk[len(it.stk)-1]
    it.stk = it.stk[:len(it.stk)-1]
    it.pushAll(top.Right)
    return top.Val
}

func (it *BSTIterator) HasNext() bool {
    return len(it.stk) > 0
}
