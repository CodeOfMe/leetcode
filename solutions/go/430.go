// 430. Flatten a Multilevel Doubly Linked List
package sol

// Node 多维双向链表节点：prev/next/child
type Node struct {
	Val   int
	Prev  *Node
	Next  *Node
	Child *Node
}

// flatten 用节点栈 DFS 下钻 child 分支，忠实还原 Python 的迭代栈写法
func flatten(head *Node) *Node {
	root := head
	cur := head
	var stack []*Node
	for len(stack) > 0 || cur != nil {
		if cur.Child != nil {
			if cur.Next != nil {
				stack = append(stack, cur.Next)
			}
			newNode := cur.Child
			newNode.Prev = cur
			cur.Child = nil
			cur.Next = newNode
			cur = newNode
		} else if cur.Next == nil && len(stack) > 0 {
			cur.Next = stack[len(stack)-1]
			stack = stack[:len(stack)-1]
			cur.Next.Prev = cur
			cur = cur.Next
		} else {
			cur = cur.Next
		}
	}
	return root
}
