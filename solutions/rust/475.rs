// 475. Heaters
impl Solution {
    // 对供暖器排序后，对每个房屋二分查找最近的供暖器，取最大半径
    pub fn find_radius(houses: Vec<i32>, mut heaters: Vec<i32>) -> i32 {
        heaters.sort();
        let mut r = 0;
        for h in houses {
            // bisect_left：第一个 >= h 的位置
            let ind = heaters.partition_point(|&x| x < h);
            if ind == heaters.len() {
                r = r.max(h - heaters[heaters.len() - 1]);
            } else if ind == 0 {
                r = r.max(heaters[0] - h);
            } else {
                r = r.max((heaters[ind] - h).min(h - heaters[ind - 1]));
            }
        }
        r
    }
}
