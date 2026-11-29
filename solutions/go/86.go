// 86. Partition List
package sol

type ListNode struct {
    Val  int
    Next *ListNode
}

// 分区链表：所有小于 x 的节点排在大于等于 x 的节点之前，保持各自相对顺序
func partition(head *ListNode, x int) *ListNode {
    // 两个虚拟头节点，分别串接小于 x 与大于等于 x 的节点
    lessHead := &ListNode{Val: -1}
    greatHead := &ListNode{Val: -1}
    less := lessHead
    great := greatHead

    for head != nil {
        if head.Val < x {
            less.Next = head
            less = head
        } else {
            great.Next = head
            great = head
        }
        head = head.Next
    }

    less.Next = greatHead.Next // 连接两个链表
    great.Next = nil

    return lessHead.Next // 返回新的头节点
}
