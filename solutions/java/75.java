// 75. Sort Colors
class Solution {
    // 荷兰国旗三色指针：red/white 从左扫，blue 从右扫，就地交换
    public void sortColors(int[] nums) {
        int red = 0, white = 0, blue = nums.length - 1;
        while (white <= blue) {
            if (nums[white] == 0) {
                // 遇到 0，交换 red 与 white 指向的元素，各自右移一位
                int tmp = nums[red]; nums[red] = nums[white]; nums[white] = tmp;
                red++;
                white++;
            } else if (nums[white] == 1) {
                // 遇到 1，仅将 white 右移一位，不做交换
                white++;
            } else {
                // 遇到 2，交换 blue 与 white 指向的元素，blue 左移一位
                int tmp = nums[white]; nums[white] = nums[blue]; nums[blue] = tmp;
                blue--;
            }
        }
    }
}
