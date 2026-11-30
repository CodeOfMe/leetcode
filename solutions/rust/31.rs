// 31. Next Permutation
impl Solution {
    pub fn next_permutation(nums: &mut Vec<i32>) {
        // 从后向前找第一个可比位置 l，再找比它大的最右元素 r 交换，剩余部分排序
        let n = nums.len();
        if n <= 1 {
            return;
        }
        let mut perm = false;
        let mut l: i32 = n as i32 - 2;

        while l >= 0 {
            let li = l as usize;
            // 找比 nums[l] 大的最右元素 r
            let mut r: i32 = n as i32 - 1;
            while l < r && nums[r as usize] <= nums[li] {
                r -= 1;
            }

            if r <= l {
                // 没找到更大的元素，l 左移一位
                l -= 1;
            } else {
                // 交换 l 与 r，然后把 l+1 之后的部分升序排序得到下一个排列
                let ri = r as usize;
                nums.swap(li, ri);
                nums[li + 1..].sort_unstable();
                perm = true;
                break;
            }
        }

        if !perm {
            // 没有下一个排列，整体升序排序
            nums.sort_unstable();
        }
    }
}
