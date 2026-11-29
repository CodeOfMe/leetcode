// 108. Convert Sorted Array to Binary Search Tree
impl Solution {
    // 取中间索引为根（mid = len/2，向下取整），递归构建左右子树
    fn build(nums: &Vec<i32>, lo: usize, hi: usize) -> Option<Box<TreeNode>> {
        if lo >= hi {
            return None; // 空区间返回 None
        }
        let mid = (lo + hi) / 2;
        let mut root = Box::new(TreeNode { val: nums[mid], left: None, right: None });
        root.left = Self::build(nums, lo, mid);
        root.right = Self::build(nums, mid + 1, hi);
        Some(root)
    }

    pub fn sorted_array_to_bst(nums: Vec<i32>) -> Option<Box<TreeNode>> {
        Self::build(&nums, 0, nums.len())
    }
}
