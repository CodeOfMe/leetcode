// 708. Insert into a Sorted Circular Linked List
package sol

type Node struct {
    Val  int
    Next *Node
}

func insert(head *Node, insertVal int) *Node {
	// 空链表：构造自环单节点
	if head == nil {
		node := &Node{Val: insertVal}
		node.Next = node
		return node
	}
	root := head
	mn := &Node{Val: int(^uint(0) >> 1)} // INT_MAX
	mx := &Node{Val: -int(^uint(0) >> 1) - 1} // INT_MIN
	for {
		if head.Val > mx.Val {
			mx = head
		}
		if head.Val < mn.Val {
			mn = head
		}
		if (head.Val <= insertVal && insertVal <= head.Next.Val) ||
			(insertVal >= head.Val && head.Val > head.Next.Val) {
			node := &Node{Val: insertVal, Next: head.Next}
			head.Next = node
			return root
		}
		head = head.Next
		if head == root {
			break
		}
	}
	node := &Node{Val: insertVal}
	if insertVal > mx.Val {
		node.Next = mx.Next
		mx.Next = node
	} else {
		node.Next = mn.Next
		mn.Next = node
		node.Val, mn.Val = mn.Val, node.Val
	}
	return root
}
