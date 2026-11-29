// 707. Design Linked List
package sol

type dNode struct {
	val       int
	pre, next *dNode
}

type MyLinkedList struct {
	head *dNode
	tail *dNode
	size int
}

// Constructor 初始化头尾哨兵节点
func Constructor() MyLinkedList {
	head := &dNode{val: -1}
	tail := &dNode{val: -1}
	head.next = tail
	tail.pre = head
	return MyLinkedList{head: head, tail: tail, size: 0}
}

// add 在 preNode 之后插入新节点
func (l *MyLinkedList) add(preNode *dNode, val int) {
	node := &dNode{val: val}
	node.pre = preNode
	node.next = preNode.next
	preNode.next.pre = node
	preNode.next = node
	l.size++
}

// removeNode 移除指定节点
func removeNode(node *dNode) {
	node.pre.next = node.next
	node.next.pre = node.pre
}

// forward 从 cur 向后走 (end-start) 步
func forward(start, end int, cur *dNode) *dNode {
	for start != end {
		start++
		cur = cur.next
	}
	return cur
}

// backward 从 cur 向前走 (start-end) 步
func backward(start, end int, cur *dNode) *dNode {
	for start != end {
		start--
		cur = cur.pre
	}
	return cur
}

func (l *MyLinkedList) Get(index int) int {
	if index >= 0 && index <= l.size/2 {
		return forward(0, index, l.head.next).val
	} else if l.size/2 < index && index < l.size {
		return backward(l.size-1, index, l.tail.pre).val
	}
	return -1
}

func (l *MyLinkedList) AddAtHead(val int) { l.add(l.head, val) }

func (l *MyLinkedList) AddAtTail(val int) { l.add(l.tail.pre, val) }

func (l *MyLinkedList) AddAtIndex(index int, val int) {
	if index >= 0 && index <= l.size/2 {
		l.add(forward(0, index, l.head.next).pre, val)
	} else if l.size/2 < index && index <= l.size {
		l.add(backward(l.size, index, l.tail).pre, val)
	}
}

func (l *MyLinkedList) DeleteAtIndex(index int) {
	if index >= 0 && index <= l.size/2 {
		removeNode(forward(0, index, l.head.next))
		l.size--
	} else if l.size/2 < index && index < l.size {
		removeNode(backward(l.size-1, index, l.tail.pre))
		l.size--
	}
}
