// 24. Swap Nodes in Pairs
impl Solution {
    pub fn swap_pairs(head: Option<Box<ListNode>>) -> Option<Box<ListNode>> {
        // 交换链表中每两个相邻节点（递归实现）
        let head = match head { Some(h) => h, None => return None };
        let mut second = head; // 当前节点
        let mut first = match second.next.take() {
            Some(f) => f,
            None => return Some(second), // 链表为空或只有一个节点，直接返回
        };
        // 递归处理下一个 pair，接到当前 second 之后
        second.next = Self::swap_pairs(first.next.take());
        first.next = Some(second); // 完成当前 pair 的交换
        Some(first) // 返回新的头节点
    }
}
