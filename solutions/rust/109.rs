// 109. Convert Sorted List to Binary Search Tree
impl Solution {
    // 递归从数组下标区间构造平衡 BST，取中点为根
    fn build(arr: &Vec<i32>, l: usize, r: usize) -> Option<Box<TreeNode>> {
        if l > r {
            return None; // 区间为空返回空节点
        }
        let mid = (l + r) / 2;
        let mut node = Box::new(TreeNode { val: arr[mid], left: None, right: None });
        node.left = Self::build(arr, l, mid - 1);
        node.right = Self::build(arr, mid + 1, r);
        Some(node)
    }

    // 将有序链表转换为二叉搜索树
    pub fn sorted_list_to_bst(head: Option<Box<ListNode>>) -> Option<Box<TreeNode>> {
        // 先把链表节点值存入数组
        let mut arr = Vec::new();
        let mut p = &head;
        while let Some(node) = p {
            arr.push(node.val);
            p = &node.next;
        }
        if arr.is_empty() {
            return None;
        }
        Self::build(&arr, 0, arr.len() - 1)
    }
}
