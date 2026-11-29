// 852. Peak Index in a Mountain Array
impl Solution {
    // 找到最大值对应的索引即为峰值索引
    pub fn peak_index_in_mountain_array(arr: Vec<i32>) -> i32 {
        let mut mx = arr[0];
        let mut idx = 0;
        for (i, &v) in arr.iter().enumerate() {
            if v > mx {
                mx = v;
                idx = i;
            }
        }
        idx as i32
    }
}
