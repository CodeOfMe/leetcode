// 624. Maximum Distance in Arrays
impl Solution {
    pub fn max_distance(mut arrays: Vec<Vec<i32>>) -> i32 {
        // 首先按照每个数组的第一个元素进行排序
        arrays.sort_unstable_by_key(|a| a[0]);
        // 计算以第一个数组为基准的最大距离：最后一个数组的最后一个元素减去第一个数组的第一个元素
        let mut d1 = i32::MIN;
        for i in 1..arrays.len() {
            d1 = d1.max(*arrays[i].last().unwrap());
        }
        d1 -= arrays[0][0];

        // 再次对数组进行排序，这次按照每个数组的最后一个元素进行排序
        arrays.sort_unstable_by_key(|a| *a.last().unwrap());
        // 计算以最后一个数组为基准的最大距离：最后一个数组的最后一个元素减去第一个数组的第一个元素
        let mut min_first = i32::MAX;
        for i in 0..arrays.len() - 1 {
            min_first = min_first.min(arrays[i][0]);
        }
        let d2 = *arrays[arrays.len() - 1].last().unwrap() - min_first;

        // 返回两个最大距离中的较大值
        d1.max(d2)
    }
}
