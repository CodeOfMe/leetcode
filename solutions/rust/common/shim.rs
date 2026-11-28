pub struct Solution;
#[derive(Debug, PartialEq, Eq)]
pub struct ListNode { pub val: i32, pub next: Option<Box<ListNode>> }
#[derive(Debug, PartialEq, Eq)]
pub struct TreeNode { pub val: i32, pub left: Option<Box<TreeNode>>, pub right: Option<Box<TreeNode>> }
