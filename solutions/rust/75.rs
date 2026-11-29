// 75. Sort Colors
impl Solution {
    // 荷兰国旗三色指针：red/white 从左扫，blue 从右扫，就地交换
    pub fn sort_colors(nums: &mut Vec<i32>) {
        let mut red = 0usize;
        let mut white = 0usize;
        if nums.is_empty() {
            return;
        }
        let mut blue = nums.len() - 1;
        while white <= blue {
            if nums[white] == 0 {
                // 遇到 0，交换 red 与 white 指向的元素，各自右移一位
                nums.swap(red, white);
                red += 1;
                white += 1;
            } else if nums[white] == 1 {
                // 遇到 1，仅将 white 右移一位，不做交换
                white += 1;
            } else {
                // 遇到 2，交换 blue 与 white 指向的元素，blue 左移一位
                nums.swap(white, blue);
                blue -= 1;
            }
        }
    }
}
