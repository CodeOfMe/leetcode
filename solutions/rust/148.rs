// 148. 排序链表
// 与原 Python 一致: 提取链表中的数值到数组, 再按该顺序重建链表。
impl Solution {
    pub fn sort_list(head: Option<Box<ListNode>>) -> Option<Box<ListNode>> {
        let mut ls: Vec<i32> = Vec::new();
        let mut cur = head.as_ref();
        while let Some(node) = cur {
            ls.push(node.val);
            cur = node.next.as_ref();
        }
        if ls.is_empty() {
            return None;
        }
        let mut dummy = Box::new(ListNode { val: 0, next: None });
        {
            let mut tail = &mut dummy;
            for v in ls {
                tail.next = Some(Box::new(ListNode { val: v, next: None }));
                tail = tail.next.as_mut().unwrap();
            }
        }
        dummy.next
    }
}
