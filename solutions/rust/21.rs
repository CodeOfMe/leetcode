// 21. Merge Two Sorted Lists
impl Solution {
    // 递归合并：值较小的节点作为结果头，把其 next 指向递归结果
    pub fn merge_two_lists(l1: Option<Box<ListNode>>, l2: Option<Box<ListNode>>) -> Option<Box<ListNode>> {
        match (l1, l2) {
            (None, r) => r,                    // l1 为空，返回 l2
            (l, None) => l,                    // l2 为空，返回 l1
            (Some(mut a), Some(mut b)) => {
                if a.val < b.val {
                    a.next = Self::merge_two_lists(a.next.take(), Some(b)); // 递归合并剩余部分
                    Some(a)
                } else {
                    b.next = Self::merge_two_lists(Some(a), b.next.take());
                    Some(b)
                }
            }
        }
    }
}
