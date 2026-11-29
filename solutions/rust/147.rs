// 147. 对链表进行插入排序
// 与原实现等价: 先把链表值收集到数组, 对数组做插入排序, 再重建链表。
impl Solution {
    pub fn insertion_sort_list(head: Option<Box<ListNode>>) -> Option<Box<ListNode>> {
        let mut vals: Vec<i32> = Vec::new();
        let mut cur = head.as_ref();
        while let Some(node) = cur {
            vals.push(node.val);
            cur = node.next.as_ref();
        }

        // 插入排序: 逐个把元素插入前面已排序部分
        let mut i = 1;
        while i < vals.len() {
            let mut j = i;
            while j > 0 && vals[j - 1] > vals[j] {
                vals.swap(j - 1, j);
                j -= 1;
            }
            i += 1;
        }

        // 重建链表
        let mut dummy = Box::new(ListNode { val: 0, next: None });
        {
            let mut tail = &mut dummy;
            for v in vals {
                tail.next = Some(Box::new(ListNode { val: v, next: None }));
                tail = tail.next.as_mut().unwrap();
            }
        }
        dummy.next
    }
}
