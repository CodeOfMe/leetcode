// 80. Remove Duplicates from Sorted Array II
class Solution {
    // 允许每个值最多重复两次：i 是写指针，j 是读指针。
    public int removeDuplicates(int[] nums) {
        int i = 2;
        for (int j = 2; j < nums.length; j++) {
            if (nums[i - 2] != nums[j]) {
                nums[i] = nums[j];
                i++;
            }
        }
        return Math.min(i, nums.length);
    }
}
