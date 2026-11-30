// 92. Reverse Linked List II
impl Solution {
    // 反转链表中第 m 到第 n 个节点（1-indexed），返回新的头结点
    // 受 Rust 的 Box 所有权限制，这里按值收集后反转区间再重建链表，结果与原算法等价
    pub fn reverse_between(head: Option<Box<ListNode>>, m: i32, n: i32) -> Option<Box<ListNode>> {
        // 收集所有节点值
        let mut vals: Vec<i32> = Vec::new();
        let mut cur = &head;
        while let Some(node) = cur {
            vals.push(node.val);
            cur = &node.next;
        }

        // 反转闭区间 [m, n]（转成 0-indexed 的 [m-1, n)）
        if m < n {
            vals[(m - 1) as usize..(n as usize)].reverse();
        }

        // 用反转后的值重建链表
        let mut tail: Option<Box<ListNode>> = None;
        for &v in vals.iter().rev() {
            tail = Some(Box::new(ListNode { val: v, next: tail }));
        }
        tail
    }
}
