// 698. Partition to K Equal Sum Subsets
impl Solution {
    // 深度优先搜索：把每个数字尝试放入 k 个子集之一，配合回溯剪枝
    fn dfs(nums: &Vec<i32>, i: usize, sums: &mut Vec<i32>, k: usize, target: i32) -> bool {
        if i == nums.len() {
            return true; // 所有数字都分配完毕
        }
        for j in 0..k {
            if sums[j] + nums[i] <= target {
                sums[j] += nums[i];
                if Self::dfs(nums, i + 1, sums, k, target) {
                    return true;
                }
                sums[j] -= nums[i];
            }
        }
        false
    }

    pub fn can_partition_k_subsets(mut nums: Vec<i32>, k: i32) -> bool {
        nums.sort_unstable_by(|a, b| b.cmp(a)); // 降序排序便于剪枝
        let sm: i32 = nums.iter().sum();
        let k = k as usize;
        if sm % k as i32 != 0 {
            return false;
        }
        let target = sm / k as i32;
        let mut sums = vec![0i32; k];
        Self::dfs(&nums, 0, &mut sums, k, target)
    }
}
