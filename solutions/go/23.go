// 23. Merge k Sorted Lists
package sol

import "sort"

type ListNode struct {
	Val  int
	Next *ListNode
}

func mergeKLists(lists []*ListNode) *ListNode {
	// 收集所有节点，按 val 排序后重新串接成新链表
	var nodes []*ListNode
	for _, li := range lists {
		for p := li; p != nil; p = p.Next {
			nodes = append(nodes, p)
		}
	}
	sort.Slice(nodes, func(i, j int) bool { return nodes[i].Val < nodes[j].Val })
	for i := 0; i+1 < len(nodes); i++ {
		nodes[i].Next = nodes[i+1]
	}
	if len(nodes) > 0 {
		nodes[len(nodes)-1].Next = nil
		return nodes[0] // 返回合并后的链表头部
	}
	return nil
}
