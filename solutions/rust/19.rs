// 19. Remove Nth Node From End of List
impl Solution {
    // Rust 链表所有权受限：先把各节点值取出到 Vec，删除倒数第 n 个，再重建链表
    pub fn remove_nth_from_end(head: Option<Box<ListNode>>, n: i32) -> Option<Box<ListNode>> {
        let mut vals: Vec<i32> = Vec::new();
        let mut cur = &head;
        while let Some(node) = cur {
            vals.push(node.val);
            cur = &node.next;
        }
        let len = vals.len();
        // 倒数第 n 个的下标是 len - n
        let idx = len - (n as usize);
        vals.remove(idx);
        // 从后往前头插，重建顺序与原链表一致
        let mut head_out: Option<Box<ListNode>> = None;
        for v in vals.into_iter().rev() {
            head_out = Some(Box::new(ListNode { val: v, next: head_out }));
        }
        head_out
    }
}
