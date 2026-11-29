// 23. Merge k Sorted Lists
impl Solution {
    pub fn merge_k_lists(lists: Vec<Option<Box<ListNode>>>) -> Option<Box<ListNode>> {
        // 收集所有节点值，按 val 排序后重建链表
        let mut vals: Vec<i32> = Vec::new();
        for mut li in lists {
            while let Some(mut node) = li {
                vals.push(node.val);
                li = node.next.take();
            }
        }
        vals.sort();
        // 倒序头插，得到从小到大串接的新链表
        let mut head: Option<Box<ListNode>> = None;
        for v in vals.into_iter().rev() {
            head = Some(Box::new(ListNode { val: v, next: head }));
        }
        head // 返回合并后的链表头部
    }
}
