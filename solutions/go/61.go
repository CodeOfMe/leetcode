// 61. Rotate List
package sol

type ListNode struct {
	Val  int
	Next *ListNode
}

func rotateRight(head *ListNode, k int) *ListNode {
	// 求长度，成环后在断点处断开
	if head == nil || head.Next == nil || k == 0 {
		return head
	}
	length := 1
	last := head
	for last.Next != nil {
		last = last.Next
		length++
	}
	k %= length
	if k == 0 {
		return head
	}
	tail := head
	for i := 0; i < length-k-1; i++ {
		tail = tail.Next
	}
	start := tail.Next
	tail.Next = nil
	last.Next = head
	return start
}
