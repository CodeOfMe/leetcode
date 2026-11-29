// 1095. Find in Mountain Array
// MountainArray 的 API 接口（题面提供，这里给出最小自洽定义以便单文件编译）。
pub trait MountainArray {
    fn get(&self, index: i32) -> i32;
    fn length(&self) -> i32;
}

impl Solution {
    // 先二分找到峰值 pivot，再在左侧升序段、右侧降序段分别二分查找 target。
    pub fn find_in_mountain_array(target: i32, mountain_arr: &dyn MountainArray) -> i32 {
        let len = mountain_arr.length();

        // 找峰值
        let mut l = 0i32;
        let mut r = len - 1;
        let mut pivot = 0i32;
        while l <= r {
            let mid = (l + r) / 2;
            let md = mountain_arr.get(mid);
            // 中间点的左右值，判断是否为峰值点
            if mid > 0 && mountain_arr.get(mid - 1) < md && md > mountain_arr.get(mid + 1) {
                pivot = mid;
                break;
            } else if md < mountain_arr.get(mid + 1) {
                l = mid + 1; // 右侧递增
            } else {
                r = mid - 1; // 左侧递减
            }
        }

        // 在左侧升序部分查找目标值
        let mut l = 0i32;
        let mut r = pivot;
        while l <= r {
            let mid = (l + r) / 2;
            let md = mountain_arr.get(mid);
            if md == target {
                return mid; // 找到目标值，返回索引
            } else if md < target {
                l = mid + 1; // 目标在右侧
            } else {
                r = mid - 1; // 目标在左侧
            }
        }

        // 在右侧递减部分查找目标值
        let mut l = pivot;
        let mut r = len - 1;
        while l <= r {
            let mid = (l + r) / 2;
            let md = mountain_arr.get(mid);
            if md == target {
                return mid; // 找到目标值，返回索引
            } else if md > target {
                r = mid - 1; // 目标在左侧
            } else {
                l = mid + 1; // 目标在右侧
            }
        }

        -1 // 没找到目标值
    }
}
