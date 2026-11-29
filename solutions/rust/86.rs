// 86. Partition List
// 分区链表：所有小于 x 的节点排在大于等于 x 的节点之前，保持各自相对顺序
impl Solution {
    pub fn partition(head: Option<Box<ListNode>>, x: i32) -> Option<Box<ListNode>> {
        // 把链表值取出，按是否小于 x 分成两组（各自保持原相对顺序）
        let mut less: Vec<i32> = Vec::new();
        let mut great: Vec<i32> = Vec::new();
        let mut cur = &head;
        while let Some(n) = cur {
            if n.val < x {
                less.push(n.val);
            } else {
                great.push(n.val);
            }
            cur = &n.next;
        }

        // 拼接两组后重建链表
        let mut head_opt: Option<Box<ListNode>> = None;
        let mut tail: *mut ListNode = std::ptr::null_mut();
        for v in less.into_iter().chain(great) {
            let node = Box::new(ListNode { val: v, next: None });
            unsafe {
                if tail.is_null() {
                    head_opt = Some(node);
                    tail = &mut **head_opt.as_mut().unwrap();
                } else {
                    (*tail).next = Some(node);
                    tail = &mut **(*tail).next.as_mut().unwrap();
                }
            }
        }
        head_opt
    }
}
