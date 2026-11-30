// 445. Add Two Numbers II
package sol

// ListNode 链表节点
type ListNode struct {
    Val  int
    Next *ListNode
}

// 用切片当栈把链表顺序反转后从低位相加，复用 l1 节点写回结果（忠实还原 Python）
func addTwoNumbers(l1 *ListNode, l2 *ListNode) *ListNode {
    var s1, s2, s3 []int
    for p := l1; p != nil; p = p.Next {
        s1 = append(s1, p.Val)
    }
    for p := l2; p != nil; p = p.Next {
        s2 = append(s2, p.Val)
    }

    // 确保 s1 不短于 s2
    if len(s1) < len(s2) {
        s1, s2 = s2, s1
        l1, l2 = l2, l1
    }

    residual := 0 // 进位
    for len(s1) > 0 {
        temp := s1[len(s1)-1] + residual
        s1 = s1[:len(s1)-1]
        if len(s2) > 0 {
            temp += s2[len(s2)-1]
            s2 = s2[:len(s2)-1]
        }
        s3 = append(s3, temp%10)
        residual = temp / 10
    }

    head := &ListNode{Val: 1, Next: l1}
    p := l1
    for len(s3) > 0 {
        p.Val = s3[len(s3)-1]
        s3 = s3[:len(s3)-1]
        p = p.Next
    }
    if residual == 1 {
        return head
    }
    return head.Next
}
