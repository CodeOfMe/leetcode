// 206. Reverse Linked List
package sol

type ListNode struct {
	Val  int
	Next *ListNode
}

// reverseHelper 递归反转，pre 记录反转时的前驱节点
func reverseHelper(head, pre *ListNode) *ListNode {
	if head != nil {
		nex := head.Next          // 记录下一个节点
		head.Next = pre           // 修改当前节点指向前驱节点
		if nex != nil {
			return reverseHelper(nex, head) // 递归反转剩余链表
		}
		return head
	}
	return pre
}

func reverseList(head *ListNode) *ListNode {
	return reverseHelper(head, nil)
}
