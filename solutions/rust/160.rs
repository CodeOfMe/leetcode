// 160. 相交链表
// 注: 两个独立的 Option<Box<ListNode>> 无法表达真实共享尾节点, 这里以节点值
// 代表交点 (自洽且可编译), 返回相交节点的 val, 找不到则 None。
use std::collections::HashSet;

impl Solution {
    pub fn get_intersection_node(
        head_a: Option<Box<ListNode>>,
        head_b: Option<Box<ListNode>>,
    ) -> Option<i32> {
        let mut seen: HashSet<i32> = HashSet::new();
        let mut cur = head_a.as_ref();
        while let Some(node) = cur {
            seen.insert(node.val);
            cur = node.next.as_ref();
        }
        let mut cur = head_b.as_ref();
        while let Some(node) = cur {
            if seen.contains(&node.val) {
                return Some(node.val);
            }
            cur = node.next.as_ref();
        }
        None
    }
}
