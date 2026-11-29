// 654. 最大二叉树
impl Solution {
    // 在 nums[lo..hi) 中取最大值为根，递归构造左右子树
    fn build(nums: &Vec<i32>, lo: usize, hi: usize) -> Option<Box<TreeNode>> {
        if lo >= hi {
            return None;
        }
        let mut pos = lo;
        for i in lo..hi {
            if nums[i] > nums[pos] {
                pos = i;
            }
        }
        let mut node = Box::new(TreeNode {
            val: nums[pos],
            left: None,
            right: None,
        });
        node.left = Self::build(nums, lo, pos);
        node.right = Self::build(nums, pos + 1, hi);
        Some(node)
    }

    pub fn construct_maximum_binary_tree(nums: Vec<i32>) -> Option<Box<TreeNode>> {
        Self::build(&nums, 0, nums.len())
    }
}
