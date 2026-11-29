// 83. Remove Duplicates from Sorted List
// 删除排序链表中重复的元素，每个元素只保留一次
impl Solution {
    pub fn delete_duplicates(head: Option<Box<ListNode>>) -> Option<Box<ListNode>> {
        // 把链表值取出
        let mut vals = Vec::new();
        let mut cur = &head;
        while let Some(n) = cur {
            vals.push(n.val);
            cur = &n.next;
        }

        // 排序链表去重，每个值只保留一次
        let mut kept: Vec<i32> = Vec::new();
        for v in vals {
            if kept.last() != Some(&v) {
                kept.push(v);
            }
        }

        // 按保留的值重建链表
        let mut head_opt: Option<Box<ListNode>> = None;
        let mut tail: *mut ListNode = std::ptr::null_mut();
        for v in kept {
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
