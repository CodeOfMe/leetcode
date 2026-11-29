// 2. Add Two Numbers
package sol

type ListNode struct {
	Val  int
	Next *ListNode
}

func addTwoNumbers(l1 *ListNode, l2 *ListNode) *ListNode {
	left := 0                   // 进位值
	dummy := &ListNode{Val: -1} // 哑节点，用于简化返回结果
	cur := dummy
	for l1 != nil || l2 != nil || left != 0 {
		sm := left // 计算当前位的和
		if l1 != nil {
			sm += l1.Val
		}
		if l2 != nil {
			sm += l2.Val
		}
		left = sm / 10 // 进位
		cur.Next = &ListNode{Val: sm % 10}
		cur = cur.Next
		if l1 != nil { // 移动指针，准备处理下一位
			l1 = l1.Next
		}
		if l2 != nil {
			l2 = l2.Next
		}
	}
	return dummy.Next // 返回真正的头节点
}
