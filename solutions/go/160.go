// 160. Intersection of Two Linked Lists
package sol

// ListNode 单链表节点定义
type ListNode struct {
	Val  int
	Next *ListNode
}

func getIntersectionNode(headA, headB *ListNode) *ListNode {
	r1, r2 := headA, headB
	l1, l2 := 0, 0
	for headA != nil {
		headA, l1 = headA.Next, l1+1
	}
	for headB != nil {
		headB, l2 = headB.Next, l2+1
	}
	// 先让较长的链表前进，对齐两链表尾部
	for l1 > l2 {
		r1, l1 = r1.Next, l1-1
	}
	for l2 > l1 {
		r2, l2 = r2.Next, l2-1
	}
	// 同步前进直到相遇（交点或同时为 nil）
	for r1 != r2 {
		r1, r2 = r1.Next, r2.Next
	}
	return r1
}
