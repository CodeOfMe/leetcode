// 203. Remove Linked List Elements
package sol

type ListNode struct {
	Val  int
	Next *ListNode
}

// removeElements 移除链表中的指定值节点
func removeElements(head *ListNode, val int) *ListNode {
	// 使用虚拟头节点简化边界情况处理
	dummy := &ListNode{Val: 0} // 虚拟头节点（对应 Python 的 ListNode(None)）
	dummy.Next = head
	prev := dummy
	curr := head

	for curr != nil {
		if curr.Val == val {
			// 当前节点值等于目标值，跳过当前节点
			if curr == head {
				head = head.Next
			} else {
				prev.Next = curr.Next
			}
		} else {
			// 当前节点值不等于目标值，移动指针到下一个节点
			prev = curr
		}
		curr = curr.Next
	}

	return head
}
