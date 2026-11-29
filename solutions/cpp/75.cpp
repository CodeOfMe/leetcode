// 75. Sort Colors
#include "common.h"
class Solution {
public:
    // 荷兰国旗三色指针：red/white 从左扫，blue 从右扫，就地交换
    void sortColors(vector<int>& nums) {
        int red = 0, white = 0, blue = (int)nums.size() - 1;
        while (white <= blue) {
            if (nums[white] == 0) {
                // 遇到 0，交换 red 与 white 指向的元素，各自右移一位
                swap(nums[red], nums[white]);
                red++;
                white++;
            } else if (nums[white] == 1) {
                // 遇到 1，仅将 white 右移一位，不做交换
                white++;
            } else {
                // 遇到 2，交换 blue 与 white 指向的元素，blue 左移一位
                swap(nums[white], nums[blue]);
                blue--;
            }
        }
    }
};
