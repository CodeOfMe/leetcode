// 143. Reorder List
package sol

// ListNode 单链表节点定义
type ListNode struct {
	Val  int
	Next *ListNode
}

// reorderList 重新排序链表，将节点按顺序交错排列：1->n->2->n-1->...
func reorderList(head *ListNode) {
	if head != nil {
		// 将链表节点存入数组
		arr := []*ListNode{}
		for head != nil {
			arr = append(arr, head)
			head = head.Next
		}

		l, r := 0, len(arr)-1
		dummy := &ListNode{Val: 0}
		prev := dummy
		// 双指针从两端交替插入
		for l < r {
			prev.Next = arr[l]
			arr[l].Next = arr[r]
			prev = arr[r]
			l++
			r--
		}
		// 处理奇数个节点的情况
		if l == r {
			prev.Next = arr[l]
		}
		// 断开重排后的末尾，防止形成环
		arr[l].Next = nil
	}
}
