// 82. Remove Duplicates from Sorted List II
// 删除链表中所有出现重复的元素，返回不含重复值节点的新链表头结点
impl Solution {
    pub fn delete_duplicates(head: Option<Box<ListNode>>) -> Option<Box<ListNode>> {
        // 把链表值取出，便于处理"整段重复全部删除"的语义
        let mut vals = Vec::new();
        let mut cur = &head;
        while let Some(n) = cur {
            vals.push(n.val);
            cur = &n.next;
        }

        // 扫描升序序列，只保留出现一次的数值
        let mut kept: Vec<i32> = Vec::new();
        let mut i = 0;
        while i < vals.len() {
            let mut j = i + 1;
            while j < vals.len() && vals[j] == vals[i] {
                j += 1;
            }
            if j - i == 1 {
                kept.push(vals[i]); // 未重复，保留
            }
            i = j;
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
